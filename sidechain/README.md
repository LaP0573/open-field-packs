# sidechain

One tape track ducks another. Pick a track, pick what it listens to (another track, or the beat), and it dips every time that source hits. Think of the kick pumping the bass.

## Getting there

- **Shift + mixer** opens the sidechain page. Shift + mixer again shows the stock signal-flow screen, and once more brings you back.
- **T1 to T4** pick the track that gets ducked. With 8 tracks on the unit, hold mixer and press T1 to T4 for tracks 5 to 8.

## Knobs

| Knob | Turn | Shift + turn |
| --- | --- | --- |
| blue | source: off, another track, or the beat | sensitivity: how loud a hit must be (a higher number needs a louder hit). With the beat as source: 1/2, 1/4, 1/8 or 1/16 |
| ochre | amount, 0 to 99 (99 ducks to silence) | attack, 0.5 to 50 ms |
| grey | hold, 5 ms to about 1 s | tone: what the duck listens for, 30 Hz to 8 kHz (the default hears a kick) |
| red | release, 10 ms to about 2 s | look-ahead, up to 20 ms |

- **Press blue**: bypass the duck on this track.
- **Press red**: change the release curve (out, in, linear, S).

With the setting LIGHT VISUALS on, the knobs are laid out another way: see version 11 below.

## Good to know

- The settings are saved with the tape, for all eight tracks. A new or copied tape starts from the defaults.
- It only ducks while the tape plays. Stop, and every track comes back up.
- The source is a tape track or the beat, not a live synth or the input.
- Without 8 tracks it works on tracks 1 to 4. A source set to track 5 to 8 shows off until 8 tracks is back.

## Version 11

New in 11: a setting for a lighter page.

The setting is **LIGHT VISUALS**, off at first. In the unit's settings (shift + COM, then T1), go down to PACKS, turn the ochre knob to **SIDECHAIN** and press it; the red knob turns it on or off, T1 goes back. It switches without a restart.

On, the sidechain page takes a simpler look a contributor made: a minimal drawing of the duck's envelope. In that look the knobs follow the contributor's labels on the page:

| Knob | Turn | Shift + turn |
| --- | --- | --- |
| blue | source | sensitivity (with the beat as source: 1/2, 1/4, 1/8 or 1/16) |
| ochre | attack | look-ahead |
| grey | hold | amount |
| red | release | tone |

Off, the page and its knobs are as in 10, as in the table under Knobs above.

Version 11 has run in atticusmas's emulator, op1emu, not on a unit, with open-field 0.46, the setting off and on.

To go back, copy sidechain 10 over it: [its file is at commit `1d71d7c`](https://github.com/LaP0573/open-field-packs/raw/1d71d7c18d386cbf6cbcdfc2edff68024bf155e4/sidechain.pack).
