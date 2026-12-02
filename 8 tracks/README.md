# 8 tracks

Eight tape tracks instead of four. Tracks 5 to 8 record, play, loop, lift, drop, clear and undo just like 1 to 4, and the tape, mixer and signal-flow screens show all eight.

## Controls

On the tape:

- **Hold tape + press T1 to T4**: select track 5 to 8. T1 to T4 on their own still pick 1 to 4.
- **Hold tape + hold T1 to T4**: solo track 5 to 8, the same way holding T1 to T4 solos 1 to 4. Hold several to solo them together.
- **Hold tape + shift + T1 to T4**: mute or unmute track 5 to 8. Shift + T1 to T4 still mutes 1 to 4.
- **Hold tape + blue / ochre**: volume and pan of the selected track, any of the eight.

In the mixer, on the levels page:

- **Hold the mixer key** to see tracks 5 to 8. While you hold it, the knobs set their levels, shift + a knob their pan (shift + a click puts it back in the centre), and a click of a knob or shift + T1 to T4 mutes or unmutes that track. Let go and you're back on 1 to 4.

## What's saved

Everything stays with the tape: the audio, the clips, the volume and pan of 5 to 8, and which track was selected. Mutes aren't saved, same as stock.

In disk mode, each tape folder shows `track_5.wav` to `track_8.wav` next to the usual four.

## Without the pack

The stock firmware still plays the tape: tracks 1 to 4 are stored exactly the way it stores them, and 5 to 8 sit beside them in files it leaves alone.

One thing to watch: if you record on that tape without the pack, the firmware may reuse tape that tracks 5 to 8 were using. When the pack is back, those parts of 5 to 8 play silence. Tracks 1 to 4 are never touched.

## Not tried on a unit yet

MIDI control of tracks 5 to 8 (channels 5 to 8 should set their level, pan and mute), importing a file onto `track_5.wav` to `track_8.wav` in disk mode, and the cassette and mini-disc tape styles with eight tracks.

## Version 15

Version 15 changes nothing you see or hear either. It lets one other pack put effects on each tape track, tracks 5 to 8 included, through the two names in the section below. If none of your packs offers them, 15 does what 14 does.

Version 15 has not run on a unit yet.

## For other packs: a stage for each tape track (version 15)

The tape has no place where a pack can work on one track's sound: the firmware mixes tracks 1 to 4 into the tape's sums, and 8 tracks adds 5 to 8 to them, all in one call. Version 15 opens that call to one other pack, which offers either name or both. 8 tracks calls them only when some pack offers them (weak names), so with no such pack nothing changes, not even the cost.

| Name | When and what |
| --- | --- |
| `op1f_tapetrain_block()` | Every block, first in the tape mixer's call. Tracks 1 to 4 stand in the firmware's own per-track buffers, after their level, pan and mute: the pack may change them there, and adds what it changed into the tape's sums itself |
| `op1f_tapetrain_ext_block(shares)` | Every block, after 8 tracks has made tracks 5 to 8. `shares`: 4 tracks of 128 words (64 left, then 64 right, Q31), each track's share of the tape's sums after its strip and the tape level, zeros for a silent track. The pack changes them in place; 8 tracks then adds the four into the sums |

Both run on the audio thread, in every block, also while the tape stands still, so an echo's tail rings on. Nothing there may wait: no log, no file, no division. Only one pack may offer each name. The names are the ones tape train already offers, so it and other packs that use them work as they are.

## Version 14

Version 14 changes nothing you see or hear. It lets another pack work on tracks 5 to 8: a pack that rewrites a tape in place, like atticusmas's speedlock (not out yet), can now change 5 to 8 along with 1 to 4, through the four names in the next section. If none of your packs uses them, 14 does exactly what 13 did, and your tapes stay as they are.

Version 14 has run on a unit, on open-field 0.33 with 28 packs. Picking, soloing and muting tracks 5 to 8, their levels in the mixer, a take on track 8 and its undo, and a restart all worked, with no fault in the unit's log, and the tape's tracks 5 to 8 came back as they were. No pack there called the four names; atticusmas ran them with speedlock on their own unit.

To go back, copy 8 tracks 13 over it: [its file is at commit `9952736`](https://github.com/LaP0573/open-field-packs/raw/99527361725810383b410ae908679955861253ec/8%20tracks.pack).

## For other packs: tracks 5 to 8 through four names (version 14)

Version 14 offers four names to every pack, so a pack that rewrites a tape in place (speedlock, which locks the tape's varispeed in) can take tracks 5 to 8 with tracks 1 to 4. Nothing of 8 tracks calls them: with no pack that asks for them, version 14 does what version 13 does. The interface stays 2: nothing that was there changed its meaning.

| Name | What it is |
| --- | --- |
| `op1f_ext_api` | A word: 1. A later meaning of the names below takes a new number |
| `op1f_ext_map(record, track)` | The map of track 5 + `track` (0 to 3) in undo record `record` (0 to 7): 969 chunk numbers, `0xFFFF` for none. The live record is the firmware's own index. The pointer is good until the next snapshot or tape load moves the records: read it in the same pass of the main loop. 0 for an argument out of range |
| `op1f_ext_quiet()` | 1 when a change of these maps crosses nothing of 8 tracks: a tape is open, no take is being recorded, the cache holds tracks 5 to 8, and no slot of the cache waits to be written back (just after a take stops, its last chunks still do) |
| `op1f_ext_put(track, chunk, physical)` | The live record's entry of track 5 + `track` at `chunk` made `physical` (`0xFFFF` for none), the way the firmware's map setter does it for tracks 1 to 4: the chunk that was there loses the live record's bit (unless it is none or the same), the new one gains it and its sum is unknown until its next whole read (unless it is none), and the map is marked for saving. 0, or -1 when an argument is out of range or it is not quiet (then nothing changed) |

How a pack uses them, the same way the firmware's own edits change tracks 1 to 4:

1. On the main loop (where the tape service and the firmware's edits run), while `op1f_ext_quiet()` answers 1, read the live record's maps.
2. Take free chunks on the firmware's reference bytes (a byte of 0, given the live record's bit, as its allocator does; 8 tracks takes its own from the top of the tape) and write the new audio there. Never write a chunk an undo record holds.
3. In one pass of the main loop, while `op1f_ext_quiet()` still answers 1:
   1. the firmware's `take_snapshot_ex` (8 tracks copies the maps of tracks 5 to 8 into the new record, so the firmware's undo takes them back);
   2. set the reference byte of every chunk taken in step 2 to the new live record's bit alone. The snapshot gives every chunk that has the old live bit the new bit as well, so a chunk taken before it keeps the old record's bit too, and after an undo of the change it would stay taken until the tape is loaded again. (Or take the chunks after the snapshot, in this same pass.)
   3. `op1f_ext_put` for every entry that changes;
   4. the firmware's map flush: 8 tracks writes the file of tracks 5 to 8 first, then the firmware's;
   5. the firmware's `invalidate_range` over the frames of every chunk that changed, as its undo does after it moves the maps: the cache reads them again, so the old audio stops playing, and a later take on tracks 5 to 8 there does not write the old audio back.

Undo and redo need nothing more: the maps of tracks 5 to 8 follow the firmware's undo index, as they always have.
