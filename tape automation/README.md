# tape automation

A level for each tape track that changes along the tape. You put marks on a track: from here on, go to this level, and take this long to get there. Set them one at a time with the tape standing still, or ride the level while the tape plays.

## Getting there

- On the tape screen, **hold the tape key**. The reels make way for the selected track's level line, and a big number shows its level at the head.
- **T1 to T4** pick the track first. With 8 tracks, hold tape and press T1 to T4 for tracks 5 to 8.

## Knobs, with the tape key held

| Knob | Turn | Press |
| --- | --- | --- |
| red | the level at the head, 0 to 99 (0 is silence, 99 the track's own level in the mixer). Changes the mark at the head, or puts a new one there | takes the mark at the head away |
| grey | how long the change takes: CUT, 1/4 beat, 1/2 beat, 1 beat, 2 beats, 1 bar, 2, 4, 8 or 16 bars, at the tape's tempo | |

A quick turn of red moves the level in steps of four.

## A ride

Play the tape, hold the tape key and turn red. Your moves are written as you make them, like riding a fader, and the older marks of that track the head passes are taken away. Let go of the tape key, or stop the tape, and the ride ends. Grey and a press of red do nothing during a ride.

## On the tape screen

With the tape key up, each mark is a small notch on its track's lane. It leans the way the level goes: like / where it rises, like \ where it falls, upright where it changes nothing.

## Good to know

- The marks are kept with the tape. They come back after a restart and when you go back to that tape, and a copy of the tape takes them along. A new tape starts with none.
- A track with no marks plays as it always did.
- A mark that starts while the one before it is still changing starts from where that one got to, so the level never jumps.
- A tape holds up to 128 marks, all its tracks together. A ride stops adding them at 120 and shows FULL beside the number.
- On its own it covers tracks 1 to 4, and all eight with 8 tracks 17 or newer. With an older 8 tracks it covers tracks 1 to 4 only, until you update 8 tracks. Without 8 tracks it needs base 56 or newer to change the sound: on an older base the marks are still set and kept, but the sound stays as it is, and the held view says NEEDS BASE 56 at the top right.
- Take 8 tracks off and the marks on tracks 5 to 8 stay with the tape: they are not shown and not heard, and they come back when 8 tracks does. They still count toward the 128, and toward the ride's 120, so FULL can come up with fewer marks on the screen than that.
- It runs alongside sidechain: a track can be ducked and follow its marks at once.
- If another pack moves the tracks around on the tape screen, the marks follow them, as long as that pack says where it draws them (base 55 or newer).

## Version 11

New in 11, with open-field 0.40 (base 61) or newer:

- The marks follow the tape screen's zoom. Zoom in or out and each notch stays with the clips around it; in 10 they kept one spacing whatever the zoom.
- The marks, and the level line with the tape key held, are drawn after every pack has drawn its frame, so a theme that repaints the tape screen no longer covers them.

On any open-field, a mark's notch no longer spills onto the next track's lane. Everything else works as in 10, and your marks stay with your tapes as they are.

One thing to know: with a theme that draws the tracks in other places, the marks stand where the tracks would be without it, until the theme says where it draws them. With 8 tracks under the CONSOLE theme of themes 20, a mark on track 2 shows on the theme's track 6.

Version 11 has run in an emulator of the unit on open-field 0.40, with 8 tracks 20 and with themes: at four zooms the notches sat within a column of the spot of the tape they mark, they stayed on top under the CONSOLE theme, each stood on its own track's lane with 8 tracks, and a mark came back after a restart. No faults in the log. It hasn't been on a unit yet.

To go back, copy tape automation 10 over it: [its file is at commit `20ef3c2`](https://github.com/LaP0573/open-field-packs/raw/20ef3c20346484a08d3c9756a79e0c3211cf4455/tape%20automation.pack).
