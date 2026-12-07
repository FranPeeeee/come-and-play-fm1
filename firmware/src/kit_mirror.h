/* SPDX-License-Identifier: GPL-3.0-only */
/* FM-1 Mirror: your firmware's screen, live and big on a computer or phone, for players who cannot read the 1.54-inch
 * display – Patrick F. Kellogg's FM-1 Mirror app (github.com/pfkellogg/fm1-mirror) and his screen_mirror module
 * (screen_mirror/, MIT). Nothing is sent unless the app asks (its hello about once a second); 3 s after the last one
 * it stops by itself.
 *
 * lcd.c hands every RAMWR's pixels here (LCD_MIRROR): they become rows for screen_mirror. The app's hello is taken
 * from the platform's SysEx frame before platform_poll would drop it (not an update), the rows go out through the
 * same SysEx queue as the installer's replies.
 *
 * Use: #define LCD_MIRROR 1 before the platform.c include, include this after it, and call mirror_poll() each
 * main-loop pass before platform_poll(): when it returns 1, draw your whole screen again (a new viewer). */
#include "screen_mirror/screen_mirror.c"

static uint32_t mr_x0, mr_x1, mr_x, mr_y;        /* the window lcd.c writes into, and where its next pixel goes */
static uint16_t mr_row[240];
static uint8_t mr_lost;                          /* rows did not fit: the next pass draws everything again */

#ifndef DINGHY_HOST
static int mr_send_wait(const uint8_t *m, unsigned n)   /* (blocking: the buffer is full in the middle of a picture) */
{
    return usb.config && !ota_wire_send(m, n) ? 0 : -1;
}
static int mr_send(const uint8_t *m, unsigned n)        /* (main loop: only what the USB queue takes now) */
{
    if (!usb.config)
        return -1;
    if (SXQ - (so_w - so_r) < (n + 2u) / 3u + 1u)
        return -2;
    return ota_wire_send(m, n) ? -1 : 0;
}
#else                                            /* the host has no USB: nothing is ever asked for or sent */
static int mr_send_wait(const uint8_t *m, unsigned n) { (void)m; (void)n; return -1; }
static int mr_send(const uint8_t *m, unsigned n) { (void)m; (void)n; return -1; }
#ifndef KIT_HOST_FRAMES
#define KIT_HOST_FRAMES
static int ota_frame_get(const uint8_t **p, uint32_t *n) { (void)p; (void)n; return 0; }
static void ota_frame_done(void) {}
#endif
#endif

static void lcd_mirror_window(uint32_t x0, uint32_t y0, uint32_t x1, uint32_t y1)
{
    (void)y1;
    mr_x0 = x0, mr_x1 = x1, mr_x = x0, mr_y = y0;
}

static void lcd_mirror_px(const void *p, uint32_t n)
{
    const uint8_t *b = (const uint8_t *)p;
    uint32_t px = n / 2u;
    if (!sm_on())
        return;
    while (px && mr_y < 240u) {
        uint32_t w = mr_x1 + 1u - mr_x, k = px < w ? px : w, i;
        for (i = 0; i < k; i++)
            mr_row[i] = (uint16_t)((uint32_t)b[2u * i] << 8 | b[2u * i + 1u]);
        if (!sm_rows(mr_row, mr_x, mr_y, k, 1)) {
            sm_poll(fm1_ms, mr_send_wait);       /* full: send what waits, then this row */
            if (!sm_rows(mr_row, mr_x, mr_y, k, 1))
                mr_lost = 1;
        }
        b += 2u * k, px -= k, mr_x += k;
        if (mr_x > mr_x1)
            mr_x = mr_x0, mr_y++;
    }
}

/* COME AND PLAY: what the hands do, for a viewer that shows it (the screen app ignores it), only while one asks:
 * F0 7D 'F' 'S' 02 type id value F7. type 0/1 a button pressed/let go, 2 an encoder (value 64 + steps), 3/4 a key
 * pressed/let go. Kept a moment when the USB queue is full, dropped when there is no USB */
static uint8_t mev[64][3], mev_w, mev_r;
static void mirror_event(uint32_t t, uint32_t id, uint32_t v)
{
    if (!sm_on() || (uint8_t)(mev_w - mev_r) >= 64u) return;
    mev[mev_w & 63u][0] = (uint8_t)t; mev[mev_w & 63u][1] = (uint8_t)(id & 127u); mev[mev_w & 63u][2] = (uint8_t)(v & 127u);
    mev_w++;
}
static void mirror_events_send(void)
{
    while (mev_r != mev_w) {
        const uint8_t *e = mev[mev_r & 63u];
        const uint8_t m[9] = {0xF0, 0x7D, 'F', 'S', 2, e[0], e[1], e[2], 0xF7};
        int r = mr_send(m, 9);
        if (r == -2) return;
        if (r) { mev_r = mev_w; return; }
        mev_r++;
    }
}
static void mirror_input(uint32_t pressed, uint32_t released, uint32_t keys)
{
    static uint32_t kprev;
    uint32_t i, d = keys ^ kprev;
    kprev = keys;
    if (!sm_on()) return;
    for (i = 0; i < 14u; i++) {
        if (pressed >> i & 1u) mirror_event(0, i, 0);
        if (released >> i & 1u) mirror_event(1, i, 0);
    }
    for (i = 0; i < 32u; i++) if (d >> i & 1u) mirror_event(keys >> i & 1u ? 3u : 4u, i, 0);
}
/* the LEDs, as the viewer draws them: F0 7D 'F' 'S' 03 then one byte per id 0..40 (0 off, 1 glow, 2 lit), sent when
 * they change (at most every 30 ms) and for a new viewer */
#define MLED_N 41u                              /* ids: buttons 0..13, keys 14..40 */
static uint8_t mled_sent[MLED_N], mled_all;
static uint32_t mled_at;
#ifndef DINGHY_HOST
static void mled_read(uint8_t *st)
{
    uint32_t p, r;
    for (p = 0; p < FM1_NCOL; p++)
        for (r = 1; r < 5u; r++) {
            int id = FM1_KEYMAP[r][p];
            if (id >= 0 && id < (int)MLED_N)
                st[id] = (uint8_t)(fm1_led[p] >> r & 1u ? 2u : (fm1_led_dim[p] | fm1_led_bg[p]) >> r & 1u ? 1u : 0u);
        }
}
#else
static void mled_read(uint8_t *st)
{
    uint32_t i;
    for (i = 0; i < MLED_N; i++) st[i] = (uint8_t)(host_leds >> i & 1u ? 2u : host_glow >> i & 1u ? 1u : 0u);
}
#endif
/* where the firmware is, so a viewer can say what each control does: F0 7D 'F' 'S' 04 page sel lfo F7,
 * sent when it changes and for a new viewer */
static uint8_t mst_sent[3], mst_all = 1;
static void mirror_state(uint32_t pg, uint32_t ln, uint32_t lf)
{
    uint8_t m[9];
    if (!sm_on()) return;
    if (!mst_all && mst_sent[0] == (uint8_t)pg && mst_sent[1] == (uint8_t)ln && mst_sent[2] == (uint8_t)lf) return;
    m[0] = 0xF0; m[1] = 0x7D; m[2] = 'F'; m[3] = 'S'; m[4] = 4;
    m[5] = (uint8_t)(pg & 127u); m[6] = (uint8_t)(ln & 127u); m[7] = (uint8_t)(lf & 127u); m[8] = 0xF7;
    if (mr_send(m, 9)) return;                  /* busy: the next pass */
    mst_sent[0] = m[5]; mst_sent[1] = m[6]; mst_sent[2] = m[7]; mst_all = 0;
}

static void mirror_leds(void)
{
    uint8_t m[6 + MLED_N];
    uint32_t p, ch = mled_all;
    if (!sm_on() || fm1_ms - mled_at < 30u) return;
    if (fm1_ms - mled_at > 1000u) ch = 1;       /* and once a second: a viewer that missed one */
    for (p = 0; p < sizeof m; p++) m[p] = 0;
    mled_read(m + 5);
    for (p = 0; p < MLED_N; p++) if (m[5 + p] != mled_sent[p]) ch = 1;
    if (!ch) return;
    m[0] = 0xF0; m[1] = 0x7D; m[2] = 'F'; m[3] = 'S'; m[4] = 3; m[5 + MLED_N] = 0xF7;
    if (mr_send(m, sizeof m)) return;           /* busy: the next pass */
    for (p = 0; p < MLED_N; p++) mled_sent[p] = m[5 + p];
    mled_all = 0; mled_at = fm1_ms;
}
static int32_t enc_take(uint32_t id)
{
    int32_t e = link_enc_take(id);
    if (e) mirror_event(2, id, (uint32_t)(64 + (e > 63 ? 63 : e < -63 ? -63 : e)));
    return e;
}

/* every main-loop pass, before platform_poll: the app's hello, then what is queued; 1 = draw the whole screen again */
static int mirror_poll(void)
{
    const uint8_t *p;
    uint32_t n;
    if (ota_frame_get(&p, &n)) {
        if (n == 4u && p[0] == 0x7Du && p[1] == 'F' && p[2] == 'S' && p[3] <= 1u) {
            const uint8_t m[6] = {0xF0, 0x7D, 'F', 'S', p[3], 0xF7};
            ota_frame_done();
            sm_sysex(m, 6);
        }
    }
    sm_poll(fm1_ms, mr_send);
    mirror_events_send();
    mirror_leds();
    if (sm_take_full_request() || (mr_lost && sm_on())) {
        mr_lost = 0; mled_all = 1; mst_all = 1;
        return 1;
    }
    return 0;
}
