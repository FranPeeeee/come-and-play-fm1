/* SPDX-License-Identifier: GPL-3.0-only */
/* The pattern generator, ported from COME AND PLAY's own engine (LimbEngine.cpp, FranP).
 *
 * The idea that matters: a line is asked for a NUMBER of notes, not for a probability. The style
 * only says where they belong. Every step is scored - the style's weight, a bar-to-bar drift, this
 * seed's standing taste, a pull towards the end of the bar - and the best ones win. Complexity then
 * adds more on top without ever changing the number you asked for.
 *
 * A bar is worked out in the main loop, into the back buffer, and swapped in at the bar line. */
#pragma once

/* the six styles, taken from the plugin's own tables (0..1 there, 0..255 here) */
static const uint8_t WEIGHT[NPOLE][NLINE][NSTEP] = {
    {   /* HOUSE */
        {255,   0,   0,   0, 255,   0,   0,   0, 255,   0,   0,   0, 255,   0,   0,  51},   /* kick */
        {  0,   0,  38,   0, 115,   0,  51,   0,   0,   0,  38,   0, 128,   0,  64,  76},   /* snare */
        {  0,   0,   0,  64, 255,   0,   0,  76,   0,   0,  51,   0, 255,   0,  89, 115},   /* clap */
        { 76,  38, 242,  38,  76,  38, 242,  38,  76,  38, 242,  38,  76,  38, 242,  51},   /* hat */
        {  0,   0,  64,   0,   0,   0,  76,   0,  51,   0,  64,   0,   0,   0,  89,  64},   /* toms */
        { 51,  76, 115,  76,  64,  76, 128,  76,  51,  76, 115,  76,  64,  76, 128,  89},   /* perc */
    },
    {   /* ROCK */
        {255,  13,  64,  89,  31,  15, 128,  46, 140,  15, 102,  64,  38,  26,  76,  46},   /* kick */
        {  0,  31,  56,  76, 255,  36,  51,  71,  13,  31,  61,  76, 255,  36,  56,  89},   /* snare */
        {  0,   0,   0,  51, 153,   0,   0,  56,   0,   0,  38,   0, 153,   0,  64,  76},   /* clap */
        {255, 128, 217, 128, 230, 128, 217, 128, 255, 128, 217, 128, 230, 128, 217, 140},   /* hat */
        {  0,  13,  38,  31,   0,  15,  46,  36,  26,  13,  51,  38,   0,  20,  64,  51},   /* toms */
        {  0,  26,  51,  31,   0,  26,  51,  36,   0,  26,  51,  31,   0,  31,  64,  46},   /* perc */
    },
    {   /* FUNK */
        {255,  13,  51, 102,  20,  13,  76, 178,  38,  13, 217,  76,  26,  89,  64,  51},   /* kick */
        {  0,  64,  38,  76, 255,  76,  51, 102,  26,  89,  51,  76, 255,  76,  64, 115},   /* snare */
        {  0,   0,   0,  38, 140,   0,   0,  51,   0,   0,  38,   0, 140,   0,  51,  64},   /* clap */
        {255, 178, 230, 178, 242, 178, 230, 191, 255, 178, 230, 178, 242, 178, 230, 191},   /* hat */
        {  0,  13,  26,  31,   0,  15,  31,  38,  20,  13,  38,  36,   0,  26,  56,  64},   /* toms */
        { 26,  38, 140,  51,  26,  38, 153,  64,  26,  38, 140,  51,  26,  51, 153,  76},   /* perc */
    },
    {   /* AFRO */
        {217,   0,   0, 204,   0,   0, 230,   0,   0,   0, 217,   0,   0,   0, 204,   0},   /* kick */
        {255,   0,   0, 230,   0,   0, 217,   0,   0,   0, 230,   0, 242,   0,   0,   0},   /* snare */
        {  0,   0,   0, 204,   0,   0, 217,   0,   0,   0,   0,   0, 204,   0,   0,   0},   /* clap */
        {255,   0, 191, 217,   0, 178, 230,   0, 242,   0, 191, 204,   0, 178, 217,   0},   /* hat */
        {204,   0,   0, 153, 191,   0,   0, 153, 204,   0,   0, 153, 191,   0, 128,   0},   /* toms */
        {242,   0,   0, 230,   0,   0, 242,   0,   0,   0, 230,   0, 242,   0,   0,   0},   /* perc */
    },
    {   /* BREAK */
        {255,  13, 204,  26,  13,  13,  64,  51,  26,  26, 217, 140,  13,  26,  51,  38},   /* kick */
        {  0,  38,  26,  51, 255,  38,  51, 153,  26, 140,  38,  51, 255,  51,  89, 128},   /* snare */
        {  0,   0,   0,  26, 128,   0,   0,  51,   0,  38,   0,   0, 128,   0,  38,  51},   /* clap */
        {255,  76, 217, 102, 230,  89, 217, 102, 255,  76, 217, 115, 230,  89, 217, 128},   /* hat */
        {  0,  13,  31,  26,   0,  20,  38,  31,  26,  15,  46,  38,   0,  31,  64,  56},   /* toms */
        {102,  76, 140,  76, 102,  76, 140,  89, 102,  76, 140,  76, 102,  89, 140, 102},   /* perc */
    },
    {   /* HIP HOP */
        {255,   0,  38,  89,  13,  13, 102,  26,  76,  13, 115,  38,  26,  13,  51,  26},   /* kick */
        {  0,  26,  38,  31, 255,  20,  31,  41,   0,  26,  38,  31, 255,  20,  36,  51},   /* snare */
        {  0,   0,   0,  31, 217,   0,   0,  36,   0,   0,  26,   0, 217,   0,  41,  56},   /* clap */
        {255,  89, 204,  89, 230,  89, 204, 102, 255,  89, 204,  89, 230, 102, 204, 115},   /* hat */
        {  0,   0,  26,  20,   0,   0,  31,  26,  15,   0,  26,  20,   0,   0,  36,  31},   /* toms */
        {  0,   0,  26,  15,   0,   0,  31,  20,   0,   0,  26,  15,   0,   0,  31,  20},   /* perc */
    },
};

/* the ride is not a loud hat: it has its own vocabulary in each style (the plugin's tables) */
static const uint8_t RIDE_W[NPOLE][NSTEP] = {
    {255,   0,  76,   0, 230,   0,  89,   0, 255,   0,  76,   0, 230,   0, 115,  51},
    {255,   0, 209,   0, 235,   0, 204,  38, 255,   0, 209,   0, 235,   0, 204,  76},
    {255,   0, 204,  51, 242,   0, 204,  64, 255,   0, 204,  51, 242,   0, 204,  76},
    {255,   0, 178, 217,   0, 166, 230,   0, 242,   0, 178, 204,   0, 166, 217,   0},
    {255,   0, 178,  64, 230,   0, 191,  51, 255,   0, 178,  76, 230,   0, 191,  89},
    {255,   0, 115,   0, 217,   0, 128,  51, 255,   0, 115,   0, 217,   0, 128,  76},
};

static const char *const POLE_NAME[NPOLE] = {"HOUSE", "ROCK", "FUNK", "AFRO", "BREAK", "HIP HOP"};

/* how many notes each style wants on each line, its own reading (the plugin's style references) */
static const uint8_t REF_NOTES[NPOLE][NLINE] = {
    {4, 0, 2,  4, 0, 0}, {3, 2, 0,  8, 0, 0}, {3, 4, 0, 16, 0, 0},
    {3, 0, 0,  9, 5, 5}, {4, 4, 0,  8, 0, 0}, {3, 2, 2,  8, 0, 0},
};
/* and how far its strokes spread in loudness, per line; the last column is the open hat */
/* the level each style gives each line, and its swing, in its own reading (the plugin's
 * StyleReference); RESET BEAT puts them back. 0..100 there, 0..127 here. */
static const uint8_t REF_LEVEL[NPOLE][NLINE] = {
    {102, 76, 83, 64, 64, 57}, { 95, 95, 76, 64, 70, 57}, { 95, 89, 76, 57, 70, 57},
    { 76, 76, 64, 64, 83, 76}, {102,102, 76, 57, 70, 57}, {108, 95, 76, 57, 70, 57},
};
static const uint8_t REF_FEEL[NPOLE] = {0, 0, 32, 0, 13, 70};
/* and the window RANDOM rolls each line's note count inside (the plugin's randomiseAll) */
static const uint8_t RND_LO[NLINE] = {1, 1, 0,  6, 0, 0};
static const uint8_t RND_HI[NLINE] = {4, 4, 4, 16, 6, 8};

static const uint8_t DYNP[NPOLE][NLINE + 1] = {
    {22, 30, 25, 40, 30, 30, 45}, {30, 45, 30, 55, 40, 35, 55}, {30, 60, 30, 60, 40, 40, 50},
    {35, 40, 30, 50, 55, 60, 50}, {35, 50, 30, 50, 40, 40, 50}, {35, 60, 30, 60, 40, 35, 55},
};
static const uint8_t HOUSENESS[NPOLE] = {255, 170, 128, 85, 51, 0};   /* how much the open hat belongs offbeat */
static const uint8_t OPENNESS[NPOLE]  = {178,  26,  26,  0, 26, 26};  /* and how often it opens at all */
static const uint8_t LATE_BIAS[NLINE] = {0, 89, 77, 0, 115, 26};      /* added notes fall late in the bar */
static const int8_t  LONE_PLACE[NLINE] = {0, 12, 14, -1, 8, -1};      /* with one note, the only place worth it */
static const uint8_t MAX_NOTES[NLINE] = {8, 8, 6, 16, 10, 10};

/* how often each shape of fill belongs to each style: tom descent, snare roll, stabs,
 * machine stutter, percussion led, sparse, kick driven */
static const uint8_t FILL_PREF[NPOLE][7] = {
    { 8, 14, 20, 34,  6, 4, 14}, {28, 26, 16,  6,  4, 2, 18}, {14, 18, 30,  6, 10, 8, 14},
    {18,  8, 18,  4, 34, 4, 14}, {12, 24, 22, 20,  4, 4, 14}, {14, 20, 20, 24,  4, 4, 14},
};

/* ---- the dice: the same bar always comes out the same way */
/* WILD picks one of twelve readings of the style AND widens the dice below; on its own the widening
 * could never beat a weight of 255 with one of 128, so the pattern would not move at all. */
static uint32_t gseed = 1;
static uint32_t gnoise(uint32_t bar, uint32_t line, uint32_t step)
{
    return hash32(gseed * 2654435761u + bar * 0x9E3779B9u + line * 7919u + step * 131u + 13u) >> 12 & 255u;
}
static int32_t blend_u8(const uint8_t *t)       /* a per-style number, across the axis */
{
    return (int32_t)t[seg_a] + (((int32_t)t[seg_b] - (int32_t)t[seg_a]) * (int32_t)seg_f) / 255;
}

/* ---- loudness. Level puts the stroke between its floor and 127; the spread opens the gap
 * between accented and weak ones around it; both ends are rounded off rather than cut, or every
 * loud stroke would pile up on 127 and the contrast asked for would vanish. */
static int32_t vel_for(int32_t lvl, int32_t accent, int32_t dyn, int32_t n, int32_t contour, int32_t floorv)
{
    int32_t spread = 76 * dyn / 100, v;
    v = floorv + (127 - floorv) * lvl / 127
      + (accent - 204) * spread / 255
      + (n - 128) * 85 * spread / 25500
      + contour * 30 * spread / 25500;
    if (v > 100)     v = 100 + 27 * (v - 100) / (v - 100 + 27);
    else if (v < 22) v = 22 - 16 * (22 - v) / (22 - v + 16);
    return clamp(v, 6, 127);
}

/* the loudness spread of one line in the style we are on, trimmed by the panel */
static int32_t line_dyn(uint32_t col)
{
    int32_t amount = set.dyn * 100 / 127;
    int32_t scale = amount <= 50 ? amount * 2 : 100 + 4 * (amount - 50);     /* 0 .. 100 .. 300 % */
    int32_t base = (int32_t)DYNP[seg_a][col]
                 + (((int32_t)DYNP[seg_b][col] - (int32_t)DYNP[seg_a][col]) * (int32_t)seg_f) / 255;
    int32_t trim = col < NLINE ? (int32_t)set.velv[col] : (int32_t)NEUTRAL;
    return clamp(base * scale / 100 * trim / (int32_t)NEUTRAL, 0, 160);
}

static int32_t gweight(uint32_t line, uint32_t step)
{
    int32_t a, b;
    if (line == L_HAT && set.snd[L_HAT] == 2u) {   /* a ride keeps its own places, not the hat's */
        a = RIDE_W[seg_a][step]; b = RIDE_W[seg_b][step];
        return a + ((b - a) * (int32_t)seg_f) / 255;
    }
    a = WEIGHT[seg_a][line][step]; b = WEIGHT[seg_b][line][step];
    return a + ((b - a) * (int32_t)seg_f) / 255;
}

static void put_hit(uint8_t v[NLINE][NSTEP], uint8_t ln[NLINE][NSTEP],
                    uint32_t line, int32_t step, uint32_t lane, int32_t vel)
{
    if (step < 0 || step >= (int32_t)NSTEP || vel <= 0) return;
    if (v[line][step] >= vel) return;           /* two strokes in one place: the louder wins */
    v[line][step] = (uint8_t)clamp(vel, 1, 127);
    ln[line][step] = (uint8_t)lane;
}

/* ---- a fill: the last few steps of the bar, cleared and rewritten.
 * Seven shapes, each style leaning on its own; never the same one twice running. */
static void gen_fill(uint32_t bar, uint8_t v[NLINE][NSTEP], uint8_t ln[NLINE][NSTEP],
                     uint32_t first, uint32_t len, uint32_t index)
{
    uint32_t k, variant = 0, tot = 0, line;
    int32_t r;
    for (k = 0; k < 7u; k++)
        tot += (uint32_t)((int32_t)FILL_PREF[seg_a][k]
                          + (((int32_t)FILL_PREF[seg_b][k] - (int32_t)FILL_PREF[seg_a][k]) * (int32_t)seg_f) / 255);
    r = (int32_t)(gnoise(index, 61u, 0u) * tot / 256u);
    for (k = 0; k < 7u; k++) {
        r -= (int32_t)FILL_PREF[seg_a][k]
           + (((int32_t)FILL_PREF[seg_b][k] - (int32_t)FILL_PREF[seg_a][k]) * (int32_t)seg_f) / 255;
        if (r <= 0) { variant = k; break; }
    }
    if (index && variant == (gnoise(index - 1u, 61u, 0u) & 7u) % 7u)
        variant = (variant + 1u + gnoise(index, 7u, 3u) * 5u / 256u) % 7u;

    for (line = 0; line < NLINE; line++)        /* the fill speaks alone */
        for (k = first; k < NSTEP; k++)
            if (!(line == L_KICK && k == first)) { v[line][k] = 0; }

    for (k = 0; k < len && first + k < NSTEP; k++) {
        uint32_t step = first + k, n = gnoise(bar, 9u, step);
        int32_t pos = len > 1u ? (int32_t)(k * 255u / (len - 1u)) : 255;
        switch (variant) {
        case 0:                                 /* a descent across the toms */
            if (!(k & 1u) || n > 115u)
                put_hit(v, ln, L_TOM, (int32_t)step, pos < 85 ? LN_TOMHI : LN_TOMLO,
                        vel_for(set.lvl[L_TOM], 191 + pos / 4, line_dyn(L_TOM), n, 0, 60));
            break;
        case 1:                                 /* a snare roll that grows */
            if (n > 30u)
                put_hit(v, ln, L_SNARE, (int32_t)step, LN_SNARE,
                        vel_for(set.lvl[L_SNARE], 115 + pos * 140 / 255, line_dyn(L_SNARE), n, 0, 60));
            break;
        case 2:                                 /* stabs, with holes */
            if (step % 4u == 3u || step % 8u == 2u || n > 204u) {
                uint32_t cl = n > 140u;
                uint32_t li = cl ? L_CLAP : L_SNARE;
                put_hit(v, ln, li, (int32_t)step, cl ? LN_CLAP : LN_SNARE,
                        vel_for(set.lvl[li], 242, line_dyn(li), n, 0, cl ? 30 : 60));
            }
            break;
        case 3:                                 /* the machine stutters */
            if (!(k & 1u))
                put_hit(v, ln, L_SNARE, (int32_t)step, LN_SNARE,
                        vel_for(set.lvl[L_SNARE], 230, line_dyn(L_SNARE), n, 0, 60));
            else if (n > 89u)
                put_hit(v, ln, L_HAT, (int32_t)step, line_lane(L_HAT, step),
                        vel_for(set.lvl[L_HAT], 128, line_dyn(L_HAT), n, 0, 60));
            break;
        case 4:                                 /* led by the percussion */
            if (step % 3u == 0u || n > 184u)
                put_hit(v, ln, L_PERC, (int32_t)step, PERC_LANE[near_pole()],
                        vel_for(set.lvl[L_PERC], 179 + pos * 76 / 255, line_dyn(L_PERC), n, 0, 30));
            if ((k & 3u) == 3u)
                put_hit(v, ln, L_TOM, (int32_t)step, LN_TOMLO,
                        vel_for(set.lvl[L_TOM], 217, line_dyn(L_TOM), n, 0, 60));
            break;
        case 5:                                 /* sparse */
            if ((step & 1u) ? n > 107u : n > 158u) {
                uint32_t tm = n > 199u;
                uint32_t li = tm ? L_TOM : L_SNARE;
                put_hit(v, ln, li, (int32_t)step, tm ? LN_TOMLO : LN_SNARE,
                        vel_for(set.lvl[li], 140 + pos * 76 / 255, line_dyn(li), n, 0, 60));
            }
            break;
        default:                                /* driven by the kick */
            if (!(k & 1u) || n > 153u)
                put_hit(v, ln, L_KICK, (int32_t)step, LN_KICK,
                        vel_for(set.lvl[L_KICK], 179 + pos * 76 / 255, line_dyn(L_KICK), n, 0, 60));
            if (k == len - 1u)
                put_hit(v, ln, L_SNARE, (int32_t)step, LN_SNARE,
                        vel_for(set.lvl[L_SNARE], 255, line_dyn(L_SNARE), n, 0, 60));
            break;
        }
    }
}

/* ---- one bar */
static void gen_bar(uint32_t bar, uint8_t v[NLINE][NSTEP], uint8_t ln[NLINE][NSTEP])
{
    uint32_t line, i, k;
    int32_t cq = (int32_t)set.comp * 2, sq = (int32_t)set.wild * 2;    /* complexity, wildness: 0..254 */
    int32_t housen, openn;
    static const uint8_t FILL_EVERY[4] = {0, 2, 4, 8};
    uint32_t every = FILL_EVERY[set.fill * 4u / 128u];

    {
        int32_t wi = (int32_t)set.wild * 12 / 128;        /* 0..11: twelve readings, 0 being the style's own */
        gseed = wi ? hash32(set.seed ^ (uint32_t)wi * 0x9E3779B9u) | 1u : set.seed;
    }
    style_split();
    housen = blend_u8(HOUSENESS);
    openn = blend_u8(OPENNESS);
    for (line = 0; line < NLINE; line++)
        for (i = 0; i < NSTEP; i++) { v[line][i] = 0; ln[line][i] = 0; }

    for (line = 0; line < NLINE; line++) {
        int16_t cs[NSTEP], cw[NSTEP];
        int32_t sc[NSTEP];
        int32_t nc = 0, ref, target, asked, extra, room, odd, a, b;
        int32_t dyn = line_dyn(line), lastopen = -10;
        int32_t ph, lobes;
        /* a muted line is still worked out: un-muting it must be heard at once, not next bar */

        ref = (int32_t)REF_NOTES[seg_a][line]
            + (((int32_t)REF_NOTES[seg_b][line] - (int32_t)REF_NOTES[seg_a][line]) * (int32_t)seg_f) / 255;
        target = set.notes[line] ? clamp((int32_t)set.notes[line] - 1, 0, (int32_t)MAX_NOTES[line]) : ref;
        /* past three fifths, complexity also brings in what the style leaves out: hip-hop has neither
         * toms nor percussion, and at the top of the knob a few of them should turn up anyway. */
        if (!target && !set.notes[line] && cq > 126)
            target = clamp((cq - 126) / 44 + 1, 0, (int32_t)MAX_NOTES[line]);
        if (!target) continue;

        odd = cq > 100 ? (cq - 100) * 255 / 154 : 0;      /* past two fifths, an odd cycle walks the bar */
        for (i = 0; i < NSTEP; i++) {
            int32_t w, n, t, pos, score;
            if ((line == L_SNARE || line == L_CLAP) && i == 0u) continue;   /* never on the downbeat */
            w = gweight(line, i);
            if (!w) continue;
            n = (int32_t)gnoise(bar, line, i);
            t = (int32_t)gnoise(0u, line + 200u, i);
            score = w;
            score += ((n - 128) * 76 / 255) * (51 + 204 * cq / 255) / 255 * (140 + 625 * sq / 255) / 255;
            score += (t - 128) * (26 + 280 * sq / 255) / 255;
            pos = (int32_t)(i * 255u / (NSTEP - 1u));
            score += (int32_t)LATE_BIAS[line] * pos / 255 * pos / 255 * 45 / 100;
            if (odd) {
                uint32_t cyc = 5u + 2u * (gnoise(0u, line + 300u, 0u) * 5u / 256u);
                score += odd * (((bar * NSTEP + i) % cyc) == 0u ? 140 : -56) / 255;
            }
            cs[nc] = (int16_t)i; sc[nc] = score; cw[nc] = (int16_t)w; nc++;
        }
        if (!nc) continue;

        asked = target < nc ? target : nc;
        for (a = 0; a < asked; a++) {                     /* the strongest places of the style */
            int32_t best = a;
            for (b = a + 1; b < nc; b++) if (sc[b] > sc[best]) best = b;
            if (best != a) {
                int32_t ts = sc[a]; int16_t tt = cs[a], tw = cw[a];
                sc[a] = sc[best]; cs[a] = cs[best]; cw[a] = cw[best];
                sc[best] = ts; cs[best] = tt; cw[best] = tw;
            }
        }
        if (asked == 1 && LONE_PLACE[line] >= 0) {        /* one note has only one place worth it */
            cs[0] = LONE_PLACE[line]; cw[0] = 255;
            for (b = nc - 1; b >= 1; b--)
                if (cs[b] == cs[0]) { cs[b] = cs[nc - 1]; sc[b] = sc[nc - 1]; cw[b] = cw[nc - 1]; nc--; }
        }
        room = nc - asked;
        /* The curve used to be cq*cq, which is flat for the whole first half of the knob: on a line
         * asking for four notes nothing at all happened before the middle. It is now concave, so the
         * first notch already adds, and the top of the knob doubles the line. */
        extra = clamp(asked * (2 * cq - cq * cq / 255) / 255, 0, room);
        if (extra > 0) {
            for (b = asked; b < nc; b++) {
                int32_t m = cs[b] % 4 == 0 ? 0 : (cs[b] % 2 == 0 ? 46 : 102);   /* the finer places first */
                sc[b] += m * cq / 255;
            }
            for (a = asked; a < asked + extra; a++) {
                int32_t best = a;
                for (b = a + 1; b < nc; b++) if (sc[b] > sc[best]) best = b;
                if (best != a) {
                    int32_t ts = sc[a]; int16_t tt = cs[a], tw = cw[a];
                    sc[a] = sc[best]; cs[a] = cs[best]; cw[a] = cw[best];
                    sc[best] = ts; cs[best] = tt; cw[best] = tw;
                }
            }
        }

        /* the slow swell across the bar: one curve per line and per bar */
        ph = (int32_t)gnoise(bar, line + 110u, 0u);
        lobes = gnoise(bar, line + 120u, 0u) < 128u ? 1 : 2;

        {   /* variation: below three fifths it only moves notes, above half it ornaments them */
            /* Four steps instead of a long ramp. Each one must be heard as a different thing:
             * 0 plays it straight, 1 moves notes about, 2 adds ornaments, 3 pushes both hard and
             * lets a note jump two steps instead of one. */
            static const int16_t V_MOVE[4] = {0, 92, 150, 205};     /* chance a free note shifts */
            static const int16_t V_ANCH[4] = {0,  0,  48,  86};     /* and a note on the beat */
            static const int16_t V_ORN[4]  = {0,  0,  70, 140};     /* pick-ups, answers, ghosts, holes */
            int32_t vl = set.var[line] & 3, vmove = V_MOVE[vl], vorn = V_ORN[vl];
            for (k = 0; k < (uint32_t)(asked + extra); k++) {
                int32_t step = cs[k], anchor = cw[k] >= 217, chance, shift, moved;
                int32_t accent, n, contour, vel, lane, ok;
                chance = anchor ? V_ANCH[vl] : vmove;
                if (chance) {
                    if ((int32_t)gnoise(bar, line + 60u, step) < chance) {
                        shift = gnoise(bar, line + 70u, step) < 128u ? -1 : 1;
                        if (vl == 3 && gnoise(bar, line + 80u, step) < 96u) shift *= 2;
                        moved = clamp(step + shift, 0, (int32_t)NSTEP - 1);
                        ok = !((line == L_SNARE || line == L_CLAP) && moved == 0);
                        for (i = 0; i < (uint32_t)(asked + extra); i++) if (cs[i] == moved) ok = 0;
                        if (ok) { cs[k] = (int16_t)moved; step = moved; }
                    }
                }
                n = (int32_t)gnoise(bar, line, step);
                accent = (step % 4 == 0) ? 179 : (step % 2 == 0) ? 111 : 61;   /* where it falls in the bar */
                if (cw[k] > accent) accent = cw[k];
                contour = sine_i((uint32_t)((step * lobes) << 28) + ((uint32_t)ph << 24)) / 128;

                lane = (int32_t)line_lane(line, (uint32_t)step);
                if (line == L_HAT && lane == LN_CHH) {     /* does this one open? */
                    int32_t bias = (step % 4 == 2) ? 255 + 230 * housen / 255
                                 : (step % 2 == 1) ? 140 * (255 - 204 * housen / 255) / 255
                                                   : 56 * (255 - 230 * housen / 255) / 255;
                    int32_t osc = openn * bias / 255;
                    if (osc > 255) osc = 255;
                    if (step % 16 != 0 && (int32_t)gnoise(bar, 20u + line, step) < osc && step - lastopen > 1) {
                        lane = LN_OHH;
                        lastopen = step;
                    }
                }
                {
                    int32_t isopen = (lane == LN_OHH);
                    int32_t lvl = isopen ? 90 : set.lvl[line];
                    int32_t dy = isopen ? line_dyn(NLINE) : dyn;
                    int32_t fl = (isopen || line == L_PERC || line == L_CLAP) ? 30 : 60;
                    vel = vel_for(lvl, accent, dy, n, contour, fl);
                }
                if (vorn && (int32_t)gnoise(bar, line + 150u, step) < vorn) {
                    int32_t which = (int32_t)gnoise(bar, line + 160u, step);
                    if (which < 71)                        /* a pick-up, an eighth before */
                        put_hit(v, ln, line, step - 2, (uint32_t)lane, vel * 45 / 100);
                    else if (which < 133)                  /* an answer, an eighth after */
                        put_hit(v, ln, line, step + 2, (uint32_t)lane, vel * 70 / 100);
                    else if (which < 219) vel = vel * 38 / 100;   /* a ghost: it barely lands */
                    else continue;                               /* or a hole where a note was */
                }
                put_hit(v, ln, line, step, (uint32_t)lane, vel);
            }
        }
    }

    if ((every && ((bar + 1u) % every) == 0u) || bar == fill_bar) {   /* the fill, at the end of its bar
                                                                       * (or asked for: ARP) */
        static const uint8_t LEN[4] = {2, 4, 4, 8};
        uint32_t index = every ? (bar + 1u) / every : bar + 1u;
        uint32_t len = LEN[gnoise(index, 71u, 0u) >> 6];
        if (cq > 140 && (index & 3u) == 3u) len *= 2u;
        if (len > NSTEP) len = NSTEP;
        gen_fill(bar, v, ln, NSTEP - len, len, index);
    }
    if ((every && bar && (bar % every) == 0u) || (fill_bar != ~0u && bar == fill_bar + 1u))   /* and a crash where it lands */
        put_hit(v, ln, L_HAT, 0, LN_CRASH, vel_for(70, 255, 20, 128, 0, 30));
}
