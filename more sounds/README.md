# more sounds

The Field stops saving once you have 500 sounds of your own. Hold a sound key to save a snapshot and you get "full!", even with gigabytes free. Snapshots, saved synth sounds and saved drum kits all count toward that 500; the factory sounds don't.

This pack takes the limit away, so you can keep saving.

## What changes

- Saving a sound or a snapshot works past 500.
- Nothing else. Your sounds, the factory sounds and the lists look and work as before.
- The unit still refuses to save when less than 16 MB of disk is free.
- On a unit set up with the classic content, that content's own limit of 100 stays.

## What it costs

- At every start the unit reads all its sound folders. Each sound adds about half a millisecond, so 1,000 more sounds make a start about half a second longer.
- Disk mode may take a little longer to open when you have a lot of sounds.

## Turning it off

Delete `more sounds.pack`, or untick it on the install page. Every sound you have still loads and plays. The unit just goes back to refusing new saves until you're under 500 again. Nothing gets rewritten or deleted.

Holding the help key (the speech bubble) while you switch on starts the unit without any packs, for that one start: same thing.

## How it works

Before the unit adds a sound, it asks itself one question: may I add one more? The pack answers yes, apart from the classic content's 100 above.
