# maestro

A chord sequencer for synth sounds. One key plays a whole chord, in the key you pick. The left half of the keyboard holds twelve chords from a library of chord sets; the right half suggests where to go next, or plays a melody over the chord. The screen shows what each key plays.

## Turn it on

`shift` + `sequencer`

1. On a synth sound, hold `shift` and press the `sequencer` key: the unit's list of sequencers.
2. Pick **MAESTRO**. It comes after the unit's own seven.
3. Press the `sequencer` key once: maestro's page comes up. Press it again for plain notes.

> After every start the sequencer is off and the keys play plain notes, until you press the `sequencer` key.

## The page

- The top row, in the knob colours: the key (**C MAJ**), the set, **HUMANIZE**, and **FIELD** or **MELODY** in the red pill at the right. **BASS** or **ARP** shows in red under it.
- Left: wind chimes, one per key, a tube per note. Blue for a chord of the key, ochre for one from outside it. The chord you played last is lit.
- Middle: the maestro on his podium, and a board naming the chord that sounds.
- Right, in **FIELD**: twelve kites, one suggestion per key. The colour is the mood, dark indigo to bright yellow; the height is how far the move goes. White keys stay in the key, black keys step outside it.

![Maestro's page in FIELD: the chimes with G lit, the board naming G, twelve kites on the right](manual/field.png)

Keys and chords are spelled the way chord charts spell them, with flats where music uses them: Bb major rather than A# major.

## Melody mode

tap `orange`

A quick press of `orange` switches **FIELD** and **MELODY**. In **MELODY** the kites make way for the choir of dolls. The front row sings the chord's own notes from its root up, the back row the key's other notes.

A right key plays its note over your chord. The arrows are the unit's octave, as always, and move the melody only.

![MELODY: the chimes and the G board, the choir of dolls on the right with their notes](manual/melody.png)

## The keys

| Press | What it does |
| --- | --- |
| a left key | Plays its chord. The kites and dolls follow the one you played last. A bare hook is an empty key. |
| a right key, in **FIELD** | Plays its suggestion while you hold it. Nothing else moves. |
| hold a right key, tap a left key | The suggestion goes onto that key. The tapped key doesn't sound; its plate takes the new name. |
| `shift` + left or right arrow | The chords' octave, -3 to +3, for everything the left keys play and the kites. It shows after the key, as **MAJ +1**. |

## The knobs

- `blue` key; press: last chord back
- `ochre` set; press: browser; hold: save
- `grey` humanize; press: strike again
- `orange` play mode; press: FIELD or MELODY

The key is any of the 24 major and minor keys, in one row. A press of `blue` puts the last chord back as the set has it. `ochre` turns through the library's sets, then your saves; `shift` + press brings the set's twelve chords back as loaded. **HUMANIZE** goes 0 to 100: each strike's timing and loudness loosen, more as it rises. The play mode is chord, bass or arp.

`shift` + press `orange` mutes the left chords (the chimes go dim): they still steer the kites and dolls, which always sound. Record the chords to tape, mute them, play a melody over them.

Under `shift`, three knobs reshape the chord you played last, and its key keeps the change as you turn: `blue` octave and inversion, seven steps (**0 ROOT**, **-1 INV1**, ...); `ochre` maj, min, dim, aug, sus2, sus4; `grey` triad, 6th, 7th, maj7, 9th, add9.

`shift` + `orange` sets **HOLD** (right) or **FREE** (left). With **HOLD** the last chord rings after you let go, until the next left key.

## Chord, bass and arp

hold `orange`

Hold `orange` down and the top row shows the play mode's settings. Turn any knob, `orange` too, to set them; hold `shift` as well for more.

- **chord**: `blue` the strum, 0 to 250 ms. `ochre` the order: low-high, high-low, alternate, outside-in, inside-out, random. **HUMANIZE** plays here.
- **bass**: each chord you hold plays a bass line instead. `blue` the pattern: hold, pulse, root-fifth, octave, walk, 1-5-8-5, arpeggio, tresillo, offbeat. `ochre` the rate: 1/4, 1/8, 1/8t, 1/16. `grey` the swing, 0 to 100. `orange` the length, 10 to 100. With `shift`: `blue` the octave, -2 to 5; `ochre` the note it's built on: chord (its lowest), root, 3rd, 5th or 7th.
- **arp**: the newest chord you hold plays one arpeggio. `blue` the pattern: up, down, up-down, converge, diverge, thumb, pinky, up in 3rds, random, shuffle, walk. `ochre` the rate, `grey` the swing, `orange` the gate, 5 to 100. With `shift`: `blue` the notes (chord, +9, power, shell, penta), `ochre` the octave (-2 to 2), `grey` the span (1 to 3 octaves), `orange` carry or restart at a new chord.

Bass and arp start on the press and follow the unit's tempo.

## Your progressions

hold `ochre`

Hold `ochre` until a line fills under the set's name. The save goes to the first free of 64 slots as "my" and its number; the set's place shows **SAVED!** and the number, or **NOT SAVED** when all are taken.

- A save keeps the twelve chords, the key, **HUMANIZE**, **HOLD** and the play mode. The play modes' settings and the chords' octave stay as you have them.
- Everything you set is kept over a restart.

> Saves are files, **01.json** to **64.json**, in the **maestro** folder in disk mode. Copy them to your computer or swap them with friends. Delete one there to free its slot.

## The set browser

tap `ochre`

- `blue` families and moods; press: tick
- `ochre` sets; press: load and close
- `grey` press: close
- `orange` press: close

A quick press of `ochre` opens it over the page. The keys keep playing.

- Left: **MINE**, the eight families and sixteen moods. A ticked one shows a small red square.
- Right: the sets that match, your saves first. A red dot marks the loaded one.
- Ticked families and **MINE** add up. Ticked moods narrow it down, and only the library's sets have moods. Nothing ticked lists everything.

![The set browser: MINE and the families on the left, POP 1 to POP 9 on the right, the red dot on POP 1](manual/browser.png)

## Good to know

- maestro plays on synth sounds.
- Without the pack, **MAESTRO** leaves the list. It changes nothing in the firmware. Your saves stay on the disk.
- It needs open-field 0.14 or later. From 0.19 melody mode redraws only what moved and runs at full frame rate; on 0.14 to 0.18 the page is slower but the same. The start screen shows the release: 1.7.3 - open-field 0.19.
