# COME AND PLAY

**A generative drum machine for the M-VAVE FM-1.**

COME AND PLAY writes the beat for you. Pick a style, set how busy it is, and it plays six instruments (kick, snare,
clap, hats, toms, percussion) that change from bar to bar the way a drummer would. You steer it with a handful of
knobs and keys rather than programming steps.

<p align="center"><img src="assets/screen.png" width="240" alt="COME AND PLAY's HOME page: six lines of steps and the performance knobs"></p>

## What it does

- **Six styles:** house, rock, funk, afro-cuban, breakbeat, hip-hop. Complexity, wildness, variation and fills shape
  what the generator writes; RANDOM and SUPER RANDOM draw new beats, EDIT undoes them.
- **Sounds:** 32 synthesised kits (the drum engine of SLOOP) and 8 sample kits (FRAN P 1 to 8). RANDOM KIT (OCT+ on
  the KIT page) gives each instrument a kit of the same family; SAVE keeps the draw as one of 8 MY KITS. Per instrument:
  level, tune, decay, filter, drive, sound variant, speed (÷2, ×1, ×2), chorus, delay and reverb sends.
- **Four LFOs** and three automation lanes recorded from the knobs.
- **16 snapshots** (changed on the bar line) and a library of 24 named projects, each with its 16 snapshots.
- **Live:** a low-pass filter, TIGHT and CRUSH on the HOME knobs; ROLL (1/4 to 1/32) on the last four white keys;
  held on the last octave's black keys: TIGHT 3 (A#), CRUSH 3 (C#), TAPE stop over a bar (D#), THROW (F#, delay and
  reverb); ARP gives a fill (tap) or a break (hold).
- **Top encoders:** PRESETS picks the kit, ALGORITHM the style, SELECT how wild it plays.
- **Record** hits from the keys, quantised to 1/16.
- MIDI in and out (USB and TRS), MIDI clock sync, a per-instrument MIDI map, USB audio, FM-1 Mirror, backup.
- **Viewer** (`tools/viewer/come-and-play-viewer.html`, Chrome): the screen live, with the buttons, encoders and keys
  lighting as they are used, for videos. Double-click: full screen.

The full manual: [MANUAL.md](MANUAL.md).

<p align="center">
<img src="assets/screens/home.jpg" width="180" alt="HOME">
<img src="assets/screens/snap.jpg" width="180" alt="Snapshots">
<img src="assets/screens/fx.jpg" width="180" alt="FX">
<img src="assets/screens/lfo.jpg" width="180" alt="LFO">
<img src="assets/screens/midi-map.jpg" width="180" alt="MIDI map">
</p>

## Pages

| Button | Page |
| --- | --- |
| HOME | The beat; FILTER, TIGHT, CRUSH, CPX (OCT- held: FEEL, DYN, FILL, AUTO) |
| White keys 1-6 | One instrument: its sound, tone, effects |
| FX | The shared delay, reverb and chorus |
| LFO (twice: 3 and 4) | The LFOs |
| SEL | The kits |
| SAVE (twice: library) | The snapshots; the library |
| GLO (1, 2, 3) | Tempo; MIDI sync and channel; MIDI map |

## Install

Download the `.fwsc` of the latest release and install it with the Firmware Hub, M-Flasher or M-VAVE's updater.
The update loader is in the package: you can go back to the factory firmware or to any other one.

## Build

As Dinghy, on which it is based: the JieLi toolchain and three files of the JieLi AC79 SDK
(`tools/get_toolchain.sh`, then `AC79_SDK=<sdk checkout> ./build.sh --release X.Y`). `tests/run_host.sh` runs the
firmware on a computer, with screenshots and audio.

The sample kits are made from the WAV files in `samples/` (one folder per kit, `Fran P 1` to `Fran P 8`) by
`tools/gen_sample_kits.py`.

## Credits

- Built on [Dinghy](https://github.com/zvenson/dinghy) by zvenson, itself based on
  [Felucca](https://github.com/hugelton/Felucca) by Leo Kuroshita (Hügelton Instruments) with the platform of
  [SLOOP](https://github.com/isod89/sloop-fm1) by isod89.
- The drum synthesis and the effects come from [SLOOP](https://github.com/isod89/sloop-fm1).
- The generator ports FranP's own plugin of the same name.
- Samples: FranP's own recordings.

See [LICENSING.md](LICENSING.md) for who made what.

## Licence

GPL-3.0-only, as Dinghy. See [LICENSE](LICENSE).
