# COME AND PLAY – Manual

COME AND PLAY is a generative drum machine for the M-VAVE FM-1. It writes the beat itself, bar after bar, the way a
drummer would play a style. You do not program steps: you choose a style and a kit, then steer how busy, how loose
and how loud it plays, and you play effects live on the keys.

The beat has six instruments, called lines: **KICK, SNARE, CLAP, HAT, TOM, PERC**. Each line has its own sound and
settings. The whole beat (style, kit, settings, recorded hits, LFOs, automation) can be stored in 16 snapshots and
in a library of 24 projects.

## Contents

- [The panel](#the-panel)
- [Getting started](#getting-started)
- [Buttons](#buttons)
- [Keys](#keys)
- [HOME](#home)
- [Instrument pages](#instrument-pages)
- [Kits (SEL)](#kits-sel)
- [FX](#fx)
- [LFO](#lfo)
- [Snapshots (SAVE)](#snapshots-save)
- [Library (SAVE twice)](#library-save-twice)
- [GLO: tempo, sync, MIDI map](#glo-tempo-sync-midi-map)
- [Recording and automation](#recording-and-automation)
- [Random, undo, reset](#random-undo-reset)
- [MIDI and USB](#midi-and-usb)
- [Viewer](#viewer)
- [Install](#install)

## The panel

| Control | Role |
| --- | --- |
| **MASTER** | Volume. |
| **SELECT** | WILD: how freely the style is read. On the tempo, kit and library pages: scrolls. |
| **PRESETS** | The kit. |
| **ALGORITHM** | The style. |
| **KNOB1–KNOB4** | The four settings shown at the bottom of the page. |
| **OCT− / OCT+** | Held: the second and third rows of knobs. Tapped: the page's own action. |
| **12 buttons** | Pages, transport and the beat functions (see [Buttons](#buttons)). |
| **27 keys** | Instruments, mutes and live effects (see [Keys](#keys)). |

The screen shows the page, the style, the tempo and the four knobs. A row of knobs held with OCT− or OCT+ shows
its own four names.

## Getting started

1. Press **PLAY/STOP**. The beat starts.
2. Turn **ALGORITHM** to change the style: HOUSE, ROCK, FUNK, AFRO, BREAK, HIP HOP.
3. Turn **PRESETS** to change the kit.
4. Turn **KNOB4** (CPX) for a busier or sparser beat, and **SELECT** (WILD) for a looser one.
5. Tap **SEQ** for a new beat in the same style. Tap **EDIT** to go back.

## Buttons

| Button | Tap | Hold |
| --- | --- | --- |
| **PLAY/STOP** | Start / stop. | – |
| **HOME** | HOME page. | – |
| **SEL** | Kit page. | – |
| **FX** | Delay, reverb and chorus page. | – |
| **LFO** | LFO 1–2. Again: LFO 3–4. | – |
| **SAVE** | Snapshots. Again: the library. On the kit page, with a random kit: keep it as a MY KIT. | – |
| **GLO** | Tempo. Again: sync and MIDI channel. Again: MIDI map. | – |
| **SEQ** | RANDOM: a new beat in the style. | RESET BEAT (0.6 s). |
| **OCT+ held + SEQ** | SUPER RANDOM: a new beat and new sounds. | – |
| **EDIT** | UNDO. | REDO (0.6 s). |
| **REC** | Recording on / off. | TAKE UNDONE (0.6 s): removes what the last take recorded. |
| **ARP** | FILL: a fill at the end of this bar (or of the next one if the bar is past its half). | BREAK: only HAT and PERC play, while held. |
| **ENV** | Not used. | – |

The button of the current page is lit. The other buttons glow faintly. EDIT glows when there is something to undo.

## Keys

The keys are named here by the labels printed on the FM-1. The 16 lower keys are numbered 1 to 16 from the left.

**Lower row (16 keys)**

| Key | Role |
| --- | --- |
| **1–6** | Open the page of KICK, SNARE, CLAP, HAT, TOM, PERC. Stopped (or with REC on), they also play the line. |
| **7–16** | Play OPEN HAT, TOM HI, CRASH, RIDE, RIM, COWBELL, CLAVE, SHAKER, CONGA, KICK 2. |
| **13–16 on HOME** | ROLL while held: 1/4, 1/8, 1/16, 1/32. The rightmost held key wins. They play nothing on HOME. |

**Upper row (11 keys)**

| Key | Role |
| --- | --- |
| **OP1–OP6** | Mute / unmute KICK, SNARE, CLAP, HAT, TOM, PERC. Lit: the line plays. |
| **PIT** | Not used. |
| **GLO** | TIGHT 3 while held: every sound is cut short. |
| **MONO** | CRUSH 3 while held: the strongest sample-rate and bit reduction. |
| **POLY** | TAPE while held (press while playing): the sound slows to a stop over one bar, then stays silent. Let go: the beat comes back in time. |
| **Last key (right)** | THROW while held: more delay and reverb, with a long delay feedback. The kick is kept out of the reverb. |

These live effects work on every page. When a held key is let go, the HOME knob of the same effect takes over again.
Below about 85 BPM, TAPE stops a little before the end of the bar (2.9 s at most).

The roles of keys 1–16 change on the snapshot, LFO, MIDI map and library pages (see those pages).

## HOME

<img src="assets/screens/home.jpg" width="240" alt="HOME">

The beat: six rows of sixteen steps, one per line, with the bar playing. The top line shows the style and the tempo,
the second line the kit. Under the steps: the current snapshot (`SNAP n`), WILD and FILL.

**Knobs, first row**

| Knob | Setting | Values |
| --- | --- | --- |
| KNOB1 | **FILTER** – low-pass filter on the whole output. Turn left to close it. | OFF, LP 1 … LP 9 (darkest) |
| KNOB2 | **TIGHT** – shortens every sound. | OFF, 1, 2, 3 |
| KNOB3 | **CRUSH** – lower sample rate and fewer bits on the whole output. | OFF, 1, 2, 3 |
| KNOB4 | **CPX** – complexity: how many notes the generator writes. | 0–9 |

**Knobs with OCT− held**

| Knob | Setting | Values |
| --- | --- | --- |
| KNOB1 | **FEEL** – swing: the off-beats are played later. | 0–9 |
| KNOB2 | **DYN** – dynamics: the difference between accents and ghost notes. | 0–9 |
| KNOB3 | **FILL** – a fill every N bars. ARP adds one at any time. | OFF, 2, 4, 8 |
| KNOB4 | **AUTO** – a new beat by itself every N bars. | OFF, 2, 4, 8, 16 |

**Encoders:** ALGORITHM = style, PRESETS = kit, SELECT = WILD (0–9: 0 plays the style as written, higher values
read it more freely).

FILTER, TIGHT and CRUSH belong to the beat: snapshots and projects keep them.

## Instrument pages

Keys 1–6 open the page of one line. The steps of that line are shown with its settings.

**First row**

| Knob | Setting | Values |
| --- | --- | --- |
| KNOB1 | **NOTES** – hits per bar. AUTO: as the style and CPX decide. | AUTO, 0 … max |
| KNOB2 | **VARIA** – how much the line changes from bar to bar, and how many ornaments. | 0–3 |
| KNOB3 | **LEVEL** – volume of the line. | 0–9 |
| KNOB4 | **SOUND** – the instrument the line plays. STYLE: chosen by the style. | see below |

SOUND per line: KICK: STYLE, KICK, KICK2 · SNARE: STYLE, SNARE, RIM, SNARE2 · CLAP: STYLE, CLAP, RIM · HAT: STYLE,
HAT, RIDE, SHAKER · TOM: STYLE, TOMS, CONGA · PERC: STYLE, CLAVE, COWBEL, SHAKER.

**OCT− held**

| Knob | Setting | Values |
| --- | --- | --- |
| KNOB1 | **SPEED** – how fast the line walks its sixteen steps. | HALF, 1X, DBL |
| KNOB2 | **TUNE** – pitch. | −64 … +63 |
| KNOB3 | **DECAY** – length of the sound. | 0–9 |
| KNOB4 | **FILT** – filter of the line. Left: low-pass. Right: high-pass. 0: off. | −64 … +63 |

**OCT+ held**

| Knob | Setting | Values |
| --- | --- | --- |
| KNOB1 | **DRIVE** – distortion. | 0–9 |
| KNOB2 | **CHOR** – send to the chorus. | 0–9 |
| KNOB3 | **DLY** – send to the delay. | 0–9 |
| KNOB4 | **REV** – send to the reverb. | 0–9 |

## Kits (SEL)

The list of kits, in three families:

- **FRAN P KITS** – 8 sample kits (FRAN P 1 to 8).
- **MY KITS** – up to 8 random kits you kept (shown only when there is one).
- **FM1 KITS** – 32 synthesised kits.

KNOB1, SELECT or PRESETS choose a kit. PRESETS works on every page and shows the kit's name.

**RANDOM KIT**

| Action | Result |
| --- | --- |
| **OCT+** | Each line takes its sound from a random kit of the same family as the current one. The list shows RANDOM KIT. Again: another draw. |
| **OCT−** | Back to the kit of the list. |
| **SAVE** (with a random kit) | Keeps the draw as MY KIT 1 to 8 (the first free one). |
| **OCT− held 1 s** (on a MY KIT) | Erases this MY KIT. |

Choosing another kit ends the draw. A random kit belongs to the beat: snapshots and projects keep it. MY KITS are
kept separately; RESET BEAT and FACTORY RESET leave them.

## FX

<img src="assets/screens/fx.jpg" width="240" alt="FX">

The three shared effects. How much each line sends to them is set on its page (OCT+ held).

| Knob | First row | OCT− held |
| --- | --- | --- |
| KNOB1 | **D.SYNC** – delay time: 1/16, 1/8T, 1/8, 1/8., 1/4, 1/4. | **R.SIZE** – reverb size |
| KNOB2 | **D.FB** – delay feedback | **R.DAMP** – reverb damping (darker tail) |
| KNOB3 | **D.TONE** – delay tone | **C.DPTH** – chorus depth |
| KNOB4 | **D.MIX** – delay level | **C.RATE** – chorus speed |

## LFO

<img src="assets/screens/lfo.jpg" width="240" alt="LFO">

Four LFOs, two per page: LFO 1 (first row) and 2 (OCT− held); press LFO again for 3 and 4.

| Knob | Setting | Values |
| --- | --- | --- |
| KNOB1 | **DEST** – what the LFO moves. | Lines: LVL, TUNE, DCY, FLT. HOME: CPX, FILT, TIGHT, CRUSH. OFF |
| KNOB2 | **WAVE** – shape. | SINE, TRI, SAW, SQR, S+H |
| KNOB3 | **RATE** – speed, in time with the tempo. | 4BAR, 2BAR, 1BAR, 1/2, 1/4, 1/8, 1/8T, 1/16, 1/16T, 1/32 |
| KNOB4 | **DEPTH** – amount and direction. | −9 … +9 |

Keys 1–6 choose the line the LFO acts on; keys 7–16 choose HOME. A knob that an LFO moves sets the centre of the
movement.

## Snapshots (SAVE)

<img src="assets/screens/snap.jpg" width="240" alt="Snapshots">

Sixteen snapshots of the whole beat, one per lower key.

| Action | Result |
| --- | --- |
| **Key held 1 s** | Stores the beat in this slot. |
| **Key tapped** | Recalls the slot. While playing, it changes on the next bar line. |
| **OCT− held + key** | Clears the slot. |

The keys of stored slots are lit; the current one blinks. The snapshots are saved with the settings and travel with
a project.

## Library (SAVE twice)

24 projects, each with its beat and its 16 snapshots. KNOB1 or SELECT choose a project.

| Action | Result |
| --- | --- |
| **OCT+** | Load. |
| **OCT+ held 1 s** | Rename. |
| **OCT−** | Save here (type a name first). |
| **OCT− held 1 s** | Erase. |

A question on screen is answered with OCT+ (yes) or OCT− (no). Saving, renaming and erasing work only when stopped
(STOP TO SAVE): writing to the flash would cut the sound.

**Typing a name:** each lower key writes letters (AB, CD, EF, GH, IJK, LM, NO, PQ, RS, TU, VW, XYZ, 123, 456, 789,
0-.). Tap again to cycle. OP1: cursor left. OP2: space. OP3: cursor right. OP4: delete.

## GLO: tempo, sync, MIDI map

<img src="assets/screens/midi-map.jpg" width="240" alt="MIDI map">

**Tempo (GLO)** – KNOB1 or SELECT: 40–240 BPM. OCT+: tap tempo. Following a MIDI clock, the tempo comes from it.

**Sync (GLO twice)**

| Knob | Setting | Values |
| --- | --- | --- |
| KNOB1 | **CLOCK** – the machine's own clock, or the MIDI clock coming in. | FREE, MIDI IN |
| KNOB2 | **MIDI** – the channel received. | OMNI, 1–16 |

OCT+, then OCT+ again: FACTORY RESET (OCT− cancels). It resets the beat and its settings; the tempo, MIDI channel,
note map and clock setting are kept, and so are the snapshots, the library and MY KITS. EDIT can undo it.

**MIDI map (GLO three times)** – a lower key chooses an instrument (and plays it); KNOB1 sets the MIDI note it sends.

## Recording and automation

**Hits:** with REC on and the beat playing, keys 1–16 record on the nearest sixteenth, on top of the generated
beat. The recorded hits belong to the beat and are kept in snapshots and projects. REC held: removes the last take.

**Knobs:** with REC on and the beat playing, turning a knob records its movement over the bar (up to three knobs at
a time). Turning a recorded knob without REC overrides it until the next bar line. RESET BEAT clears the recorded
hits and knob movements.

## Random, undo, reset

| Action | Changes |
| --- | --- |
| **RANDOM** (SEQ) | Notes and variation of each line. The kick and the snare change little. |
| **SUPER RANDOM** (OCT+ held + SEQ) | As RANDOM, plus tune, decay, filter, drive and effect sends of each line, within musical limits. Not the sound, the speed or the kit. |
| **RESET BEAT** (SEQ held) | The beat as the style writes it: HOME knobs back (FILTER, TIGHT, CRUSH off, FEEL of the style, DYN 5, FILL 4, AUTO off, CPX 0, WILD 0), lines back (TUNE, DECAY, FILT neutral, NOTES AUTO, VARIA 0, LEVEL of the style, SOUND STYLE, SPEED 1X, no sends), recordings cleared. |
| **UNDO / REDO** (EDIT) | Every change above, kit changes, loads and resets. |

## MIDI and USB

- **MIDI out** (USB and TRS): every hit of the beat as a note on channel 10, with the notes of the MIDI map.
- **MIDI in** (USB and TRS): notes play the instruments (General MIDI drum notes), on the channel set on the sync
  page. MIDI clock and start / stop when CLOCK is MIDI IN.
- **USB audio**: the FM-1 is an audio input for the computer.
- The FM-1 appears as **FM-1** on the computer.

## Viewer

`tools/viewer/come-and-play-viewer.html` shows the FM-1 live in Chrome: the screen, the buttons, encoders and keys
as they are used, the LEDs, and a caption of the last action. It is made for videos.

1. Connect the FM-1 over USB.
2. Open the page in Chrome (Safari has no Web MIDI) and allow MIDI.
3. The page finds the FM-1. If there are several MIDI devices, click its name at the bottom.
4. Double-click: full screen. The bar at the bottom hides when the mouse is still.

The FM-1 Mirror app (Patrick F. Kellogg) also works: it shows the screen only.

## Install

Download the `.fwsc` of the latest release and install it with the Firmware Hub, M-Flasher or M-VAVE's updater.
You can go back to the factory firmware or to any other firmware at any time.

Your data (settings, snapshots, library, MY KITS) is kept in the FM-1's flash. Another firmware may use the same
place: back up with M-Flasher before switching if you want to keep it.
