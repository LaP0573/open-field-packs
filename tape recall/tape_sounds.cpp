// The sounds part of the pack `tape recall`, version 12, for OS 1.7.3 under a base with the mark op1f_sounds_2.
//
// Each tape has an id N, kept with it as the member tape_sounds of its file ({"id":N,"version":1}). While the setting
// PER TAPE is on, a tape keeps sounds of its own, one by one, in the pack's hidden folder: t<N>/synth_K.json or
// drum_K.json (K 0 to 7) and, for a sampler or a kit, its recording t<N>/synth_K.raw or drum_K.raw. The slot a
// tape's sound is on has its recording too (below), so no move has to be finished at the next start.
//
// SAVE SLOTS says which: 1 BY 1 the sounds changed while the tape is loaded and those a note was played on (heard by the
// card's notes ask: the keyboard, MIDI, a sequencer), ALL all sixteen. LOAD SLOTS says when they come back at a tape change:
// 1 BY 1 a slot when he goes to it (the synth, the drum or
// the sequencer opened, another slot picked), ALL one after the other at once, the one he goes to first. ACTIVE SOUND is
// for the slot in use at the change: STAY it plays on until he goes to a slot, SWITCH it is loaded first of all.
// Each load is one op1f_sound_load or op1f_sound_set_load of the base.
//
// How a change is seen: the unit writes a changed sound into its slots file through its background worker. When the
// worker's ring moved and is empty again, the two slots files are read (16 KB); only where one changed is the kind's set
// taken with the packs' values (op1f_sound_set_save, over frames) and its eight elements compared, by a hash, with what
// was last kept. Nothing is read while nothing happens. At a tape change both kinds are looked at once for the tape left.
//
// A recording is never in two places without need. While its tape's sound is on the slot, the slot's own file is it; when
// another tape's sound is loaded there it goes to the folder by rename. It is copied only when its tape is left and the slot
// plays on, or a new tape keeps it too: in pieces, by jobs on the unit's background worker, so that no frame waits.
//
// The journal, two files written in turn, state_a.txt and state_b.txt, each one line:
//   4 <seq> <next> <copy_to> <copy_from> <seen> <fresh> <fresh_was> <holder x 16> <hash x 16> <check>
// next: the next id to give; copy_to, copy_from: a tape copied and its original, until its files are copied; seen: the
// last tape read; fresh, fresh_was: an id just given and what the tape read before; holder: the tape whose kept sound a
// slot holds (0 none); hash: the slot's sound when it was last kept or loaded. A change the power cut before it was kept
// is found by its hash at the next start.
//
// Version 9's folders are taken over: its journal (version 3) says which slots hold their tape's sounds, which are then
// kept as changed ones; a whole set (t<N>/synth_slots.json, drum_slots.json and the marker t<N>.set) is taken apart into
// single sounds when its tape is loaded.
//
// The tape's id, the tidy of deleted tapes and the tapes beside others are version 9's.

#include "build_r6e_card.h"

typedef unsigned int u32;

// Base 58's calls (level 7, mark op1f_sounds_2) are declared in its header, and required: under a base without the
// mark the loader leaves the pack out. The pack tests for that part of the base by the mark alone (read in the frame),
// never by a base's number.
#if defined(OP1F_HOST)
// For the part's PC test alone, which reads the mark through a pointer of its own and names the take flag by its
// earlier name.
extern "C" const unsigned op1f_sounds_2;
enum { SOUND_TAKE_FILE = OP1F_SOUND_TAKE_FILE };
#endif

// Base 79's tapes on the unit and sub folders, as weak names: on an older base the marks' addresses are 0 and none of
// these is called (the tidy is left out).
extern "C" const unsigned op1f_tapes_1 OP1F_NAMED("op1f_tapes_1") __attribute__((weak));
extern "C" const unsigned op1f_sub_folders_1 OP1F_NAMED("op1f_sub_folders_1") __attribute__((weak));
extern "C" int op1f_tape_place(const Op1fCard* card, unsigned place, const char* key, Op1fTapePlace* out, char* text, unsigned room)
    OP1F_NAMED("op1f_tape_place") __attribute__((weak));
extern "C" int op1f_folders(const Op1fCard* card, unsigned folder, char* names, unsigned room) OP1F_NAMED("op1f_folders") __attribute__((weak));
extern "C" int op1f_list_in(const Op1fCard* card, unsigned folder, const char* sub, char* names, unsigned room) OP1F_NAMED("op1f_list_in")
    __attribute__((weak));
extern "C" int op1f_remove_folder(const Op1fCard* card, unsigned folder, const char* sub) OP1F_NAMED("op1f_remove_folder") __attribute__((weak));

// The look's calls on files that are not the pack's own (the base's file calls answer for a pack's own folders alone):
// the firmware's, each as open-field's base meets it (module/build_r2_folders.cpp, module/build_b68_read_part.cpp). They
// only list and read.
#if !defined(OP1F_HOST)                                   // the part's PC test defines its own
typedef void* (*DirOpenFn)(const char* path);             // 0 when the folder cannot be opened
typedef const char* (*DirNextFn)(void* dir);              // an entry, its name at DIR_NAME_AT; 0 at the end
typedef int (*DirCloseFn)(void* dir);
typedef int (*IsFolderFn)(const char* path);              // not 0 for a path that opens as a folder
typedef int (*FileSizeFn)(const char* path);              // -1 when there is no file
typedef int (*FileOpenFn)(const char* path, const char* mode);   // a descriptor, negative on a failure
typedef int (*FileSeekFn)(int descriptor, u32 low, u32 high, int from);   // from 0 the start: the new place's low word
typedef int (*FileReadFn)(void* buffer, int size, int count, int descriptor);   // the count read
typedef int (*FileCloseFn)(int descriptor);
#define LOOK_DIR_OPEN ((DirOpenFn)0x8c051e28u)
#define LOOK_DIR_NEXT ((DirNextFn)0x8c0a4bd0u)
#define LOOK_DIR_CLOSE ((DirCloseFn)0x8c0a57d4u)
#define LOOK_IS_FOLDER ((IsFolderFn)0x8c052054u)
#define LOOK_FILE_SIZE ((FileSizeFn)0x8c051f9cu)
#define LOOK_FILE_OPEN ((FileOpenFn)0x8fc8a9d8u)
#define LOOK_FILE_SEEK ((FileSeekFn)0x8c0a3630u)
#define LOOK_FILE_READ ((FileReadFn)0x8fc8a9a8u)
#define LOOK_FILE_CLOSE ((FileCloseFn)0x8fc8a994u)
#define LOOK_READ_MODE ((const char*)0x848daec0u)         // the firmware's own "rb", which its open compares the mode with
#endif

static const char LOG_FILE[] = "packs/tape_sounds.cpp";
static const char KEPT[] = "tape_sounds";                 // the member of the tape's file (the keeps ask's key)
static const char STATE_FILE[] = "state.txt";             // versions 1 and 2's, left alone
static const char* const JOURNAL[2] = { "state_a.txt", "state_b.txt" };
static const char NOW_FOLDER[] = "now";                   // the unit's sets as last taken: now/synth_slots.json, drum_slots.json
static const char ROOT[] = "user/pf/tape sounds/";        // the card's folder on the unit's disk

extern "C" const Op1fCard op1f_card_tape_recall OP1F_NAMED("op1f_card_tape_recall");
extern "C" unsigned tape_recall_aside(void) OP1F_NAMED("tape_recall_aside");   // tape_recall.cpp: 0 in any frame of a base before 83

// The firmware's calls the copies are made with, on its background worker (each as save mod 17 used them on a unit).
typedef void (*JobFn)(u32 argument);
typedef void (*PostFn)(u32 argument, u32 flag, JobFn job);         // the worker calls job(argument), in its turn
typedef int (*OpenFn)(const char* path, const char* mode);         // -1 when it fails
typedef int (*MoveFn)(void* data, u32 size, u32 count, int handle);   // read or write: the count done
typedef void (*CloseFn)(int handle);
typedef int (*RenameFn)(const char* from, const char* to);         // not 0 when made; a target there is replaced
typedef int (*RemoveFn)(const char* path);
typedef int (*MakeFoldersFn)(const char* path);                    // the parts a slash ends
#define STOCK_POST ((PostFn)0x8d4eb734u)
#define STOCK_OPEN ((OpenFn)0x8fcba988u)
#define STOCK_READ ((MoveFn)0x8fcba954u)
#define STOCK_WRITE ((MoveFn)0x8fcba8c0u)
#define STOCK_CLOSE ((CloseFn)0x8fcba8acu)
#define STOCK_RENAME ((RenameFn)0x8c051f88u)
#define STOCK_REMOVE ((RemoveFn)0x8fcbefb4u)
#define STOCK_MAKE_FOLDERS ((MakeFoldersFn)0x8c05206cu)
#define RD32(a) (*(volatile u32*)(a))
static const u32 INSTRUMENT = 0x11902da4u;                // 0 the synth plays, 1 the drum
static const u32 SHOWN_SYNTH = 0x11904704u, SHOWN_DRUM = 0x11904708u;   // the slot in use
static const u32 WORKER_JOB = 0x08022788u, WORKER_NEXT = 0x08023200u, WORKER_FREE = 0x08023204u;   // the worker's job; its ring's two ends

enum {
    FOLDER = 0,                 // the card's one folder, hidden
    OPTION_PER_TAPE = 0,
    OPTION_SAVE = 1,            // SAVE SLOTS, LOAD SLOTS, ACTIVE SOUND, IMPORT/EXPORT
    OPTION_LOAD = 2,
    OPTION_ACTIVE = 3,
    OPTION_FILES = 4,
    NOTE_MS = 60000,            // the note "sounds" goes after this at the latest
    RAW_SYNTH = 1058400,        // the longest recording a slot holds, in bytes
    RAW_DRUM = 3527992,
    FRAME_BYTES = 36,           // what the frame must hand: `disk` (level 3)
    SETTLE_MS = 3000,           // nothing before this, after the first frame (the disk mode's time left out)
    QUIET_MS = 500,             // the worker idle this long: the slots files are looked at
    LOAD_MS = 20000,            // a load not told after this is given up
    AGAIN_MS = 10000,           // after a fault on the disk
    LINES_MOST = 96,            // lines a start
    SLOTS = 16,                 // 0 to 7 the synth slots, 8 to 15 the drum slots
    ALL_SLOTS = 0xffff,
    TEXT_ROOM = 96,             // the tape's value
    FILE_ROOM = 520,            // a journal line: forty-one words
    WORDS = 38,                 // the journal's words between seq and check
    V3_WORDS = 15,              // version 9's
    NAME_ROOM = 40,
    LIST_ROOM = 32768,
    FAULTS_SAID = 4,
    STATE_VERSION = 4,
    KEPT_VERSION = 1,
    ID_MOST = 0x7fffffff,       // a value's whole numbers are 32-bit signed
    TIDY_MS = 10000,            // the tidy not before this (live)
    PLACES = 8,                 // the unit's tape places
    TIDY_MOST = 64,             // sets removed at most a start
    JOURNAL_IDS = 8,            // journal_ids()
    USED_ROOM = 24,             // the ids in use: eight places and the journal's
    PATH_MOST = 80,             // base 79: a name with a sub folder
    PATH_ROOM = 96,
    IO_BYTES = 32768,           // a piece of a recording; IO_PIECES of them a job
    IO_PIECES = 4,
    // The look (tape recall 8). ts.list in three parts: the names of the folder looked through, the folders still to
    // look through, the piece of a file just read.
    LOOK_NAMES = 16384,
    LOOK_FOLDERS = 8192,
    LOOK_PIECE = LIST_ROOM - LOOK_NAMES - LOOK_FOLDERS,
    LOOK_OVER = 256,            // a piece begins this far before the last one's end: a value is whole in one of them
    LOOK_PATH = 320,            // a path: a name on the disk has at most 255 characters
    LOOK_A_FRAME = 8,           // names passed over a frame (a folder listed or a piece read ends the frame)
    LOOK_LARGE = 1 << 20,       // a file not named .json is read up to this size
    DIR_NAME_AT = 11
};
static_assert((int)LOOK_PIECE == 8192 && (int)LOOK_OVER > (int)TEXT_ROOM + 64, "the look's parts of ts.list");

// The tidy's phases, and the parts of a set's removal.
enum { TIDY_WAIT = 0, TIDY_READ = 1, TIDY_FOLDERS = 2, TIDY_FILES = 3, TIDY_LOOK = 4, TIDY_REMOVE = 5, TIDY_DONE = 6 };
enum { PART_MARK = 0, PART_LIST = 1, PART_NAMES = 2, PART_V1 = 3, PART_FOLDER = 4 };
enum { HAS_FOLDER = 1, HAS_MARK = 2 };
enum { V3_SAVE = 1, V3_GIVE = 2, V3_LOAD = 3, V3_TAKE = 1 };    // version 9's steps and its way to load a set of the tape's own
enum { SAVE_ONE = 0, SAVE_ALL = 1 };      // the choices in the menu's order; the base keeps a choice's number
enum { LOAD_ONE = 0, LOAD_ALL = 1 };
enum { ACTIVE_STAY = 0, ACTIVE_SWITCH = 1 };
enum { SCAN_NONE = 0, SCAN_SET = 1, SCAN_READ = 2, SCAN_KEEP = 3 };
enum { IO_NONE = 0, IO_HOLD = 1, IO_COPY = 2, IO_SAME = 3, IO_DONE = 4, IO_FAILED = 5 };   // the engine: two files compared, one copied, the ends

static struct {
    volatile u32 told;                          // tape_sounds_part_changed's bits for the tape (1 << how)
    volatile u32 last_load;                     // the later tape load told: OP1F_KEPT_LOADED or OP1F_KEPT_MADE
    volatile u32 loaded;                        // slots told loaded after our own ask (bit i: synth i, drum i - 8)
    volatile u32 user;                          // slots given another sound by hand
    volatile u32 asked;                         // the slot our load is under way for (a bit), 0 none
    u32 started, last_ms, last_disk;            // the frames seen
    u32 live;                                   // ms since the first frame, the disk mode's time left out
    u32 state_read, said_read, said_list;
    u32 next, copy_to, copy_from, seen, fresh, fresh_was, holder[SLOTS], hash[SLOTS];   // the journal's words
    u32 put[WORDS], put_version, seq, turn;     // the words as the newer journal file holds them, and the file to write next
    u32 filed, state_faults, again_at;          // a write made in this frame; no work on files before again_at after a fault
    u32 tape;                                   // the id of the tape loaded (one aside: of the last ordinary one), 0 not known yet
    u32 was, aside, said_aside;                 // the tape known before the last load told; the tape loaded stands aside
    u32 first_read;                             // the first tape read since the start is done
    u32 load_waits;                             // a tape load told, its value not read yet: 1 loaded, 2 made
    u32 set_waits, set_id, set_new;             // the tape's value to set, its id, a new id (the journal written first)
    u32 setting;                                // PER TAPE as last taken: 0 not looked at yet, 1 off, 2 on
    // What the tape keeps: `own` the slots of `own_tape`, whose files lie in t<src>/.
    u32 own, own_tape, src;
    u32 take_id, take_mask, take_kind, take_at, take_open;   // a whole set of version 9 taken apart: its tape, the slots, where
    u32 mig_id, mig_mask;                       // the one version 9's journal left half moved
    // The look at the slots: the tape its changes are kept for (0 none for now), its kinds, the kind at hand.
    u32 who, scan, scan_kinds, scan_kind, scan_at, scan_asked, all, adopt, force;
    u32 at[8], length[8], elements;             // the elements of the set in ts.list
    u32 ring, quiet_at, moved;                  // the worker's ring as last seen, when it last moved
    u32 file_hash[2], looked[2];                // the slots files as last looked at
    u32 raws, raw_who[SLOTS];                   // slots whose kept sound has its recording in the unit's own file alone, and its tape
    u32 raw_at;                                 // the one being copied to its tape's folder (its slot + 1)
    u32 copy_mask, copy_part;                   // a copied tape's files still to copy
    u32 want, last_mode, last_playing, last_slot, load_slot, load_at, load_set, load_take;
    u32 known;                                  // both kinds looked at since the start: `raws` is whole
    u32 keep_first, copied;                     // no look for the slots to keep yet since the tape was opened; recordings copied since
    volatile u32 noted[SLOTS];                  // a note begun on the slot since the last frame that took it (tape_sounds_part_note)
    u32 open_id, played;                        // the tape last opened, and its slots a note was played on since
    u32 bulk;                                   // slots to load without his going there
    u32 note, note_at, note_landed, note_newest;   // the note's: on, since when, the slots lit, the last one + 1   // the slot he went to; our load
    u32 lines, said_get, said_set, kept, loads, copies;
    // IMPORT/EXPORT: the id of the tape at each place, for the disk mode's folders; the place to read next; whether all
    // were read; the loaded tape's place + 1; places to hold against the ids before the disk mode.
    volatile u32 ids[PLACES];
    u32 ids_was[PLACES], ids_at, ids_known, ids_held, ids_pass, place, files_on;
    u32 bring, bring_at, bring_made, brought;   // a look for sounds the computer brought for the tape loaded: its next slot
    struct {
        volatile u32 on, running;               // IO_, and a job of ours posted and not ended
        volatile u32 at;
        u32 size;
        int from, to;
        char source[PATH_ROOM], target[PATH_ROOM], part[PATH_ROOM];
    } io;
    char text[TEXT_ROOM];                       // the tape's value
    char file[FILE_ROOM];                       // a journal line
    char list[LIST_ROOM];
    // The tidy (tape recall 7): its phase; phase 1's next place, places holding a tape, loaded, the largest id, the tape
    // loaded; the ids in use; the sets to remove (id, HAS_ bits, version 1's files: bit 2 slot + 1 for .raw), names
    // past the 64, names left alone; the removal's set, part, round, names left of the folder's list and where.
    u32 tidy, tidy_place, tidy_there, tidy_loaded, tidy_most, tidy_tape;
    u32 used[USED_ROOM], used_n;
    u32 tidy_ids[TIDY_MOST], tidy_has[TIDY_MOST], tidy_v1[TIDY_MOST], tidy_n, tidy_over, tidy_left, said_left;
    u32 tidy_at, tidy_part, tidy_round, tidy_names, tidy_name_at;
    u32 tidy_removed, tidy_failed, tidy_mark, tidy_sets, tidy_files;   // this set's files removed, not removed, its marker; all
    // The look (tape recall 8): the pass (0 the .json files, 1 the others); the folder's place among those to look
    // through and where they end; names left of the folder's and where; the file being read (its size, 0 none) and the
    // next piece's place; files read, sets kept for a file that names their tape; the path.
    u32 look_pass, look_folder, look_folders, look_names, look_name_at, look_size, look_at, look_files, look_kept;
    char look_path[LOOK_PATH];
} ts;

// ---------------------------------------------------------------- small helpers (no library)

static int may_say() {
    if (ts.lines >= (u32)LINES_MOST) return 0;
    ++ts.lines;
    return 1;
}

// The tidy sent back to its first phase (a step begun, a tape load told, the disk mode): nothing it read is carried
// over; once done for this start it stays done.
static void tidy_back() {
    if (ts.tidy != (u32)TIDY_DONE) ts.tidy = TIDY_WAIT;
}

static u32 put_text(char* out, u32 at, const char* text) {
    while (*text) out[at++] = *text++;
    return at;
}

static const u32 TENS[10] = { 1000000000u, 100000000u, 10000000u, 1000000u, 100000u, 10000u, 1000u, 100u, 10u, 1u };

// A whole number in decimal, by subtracting the powers of ten.
static u32 put_number(char* out, u32 at, u32 n) {
    u32 begun = 0;
    for (u32 k = 0; k < 10u; ++k) {
        u32 digit = 0;
        while (n >= TENS[k]) {
            n -= TENS[k];
            ++digit;
        }
        if (digit || begun || k == 9u) {
            out[at++] = (char)('0' + digit);
            begun = 1;
        }
    }
    return at;
}

// 1 when a and b are the same text.
static int same_text(const char* a, const char* b) {
    while (*a && *a == *b) {
        ++a;
        ++b;
    }
    return *a == *b;
}

// The digits at p as a whole number into *out; answers what follows them, or 0 for no digit or a number past 32 bits.
static const char* take_number(const char* p, u32* out) {
    if (*p < '0' || *p > '9') return 0;
    u32 v = 0;
    while (*p >= '0' && *p <= '9') {
        if (v > 429496728u) return 0;
        v = v * 10u + (u32)(*p - '0');
        ++p;
    }
    *out = v;
    return p;
}

static const char* skip(const char* p) {
    while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') ++p;
    return p;
}

static int same(const char* a, u32 n, const char* word) {
    for (u32 i = 0; i < n; ++i)
        if (!word[i] || word[i] != a[i]) return 0;
    return word[n] == 0;
}

static unsigned kind_of(u32 i) {
    return i >= 8u ? (unsigned)OP1F_KEEP_DRUM : (unsigned)OP1F_KEEP_SYNTH;
}

// t<id>/synth_slots or t<id>/drum_slots: a tape's set file (the base adds .json).
static void set_name(char* out, u32 id, u32 drum) {
    out[0] = 't';
    u32 at = put_number(out, 1, id);
    out[at++] = '/';
    at = put_text(out, at, drum ? "drum_slots" : "synth_slots");
    out[at] = 0;
}

// t<id>.set: the marker of a whole set.
static void mark_name(char* out, u32 id) {
    out[0] = 't';
    u32 at = put_number(out, 1, id);
    at = put_text(out, at, ".set");
    out[at] = 0;
}

// Version 1's names: t<id>-sK, t<id>-dK, and `end` (".json", ".raw" or nothing).
static void v1_name(char* out, u32 id, u32 i, const char* end) {
    out[0] = 't';
    u32 at = put_number(out, 1, id);
    out[at++] = '-';
    out[at++] = i >= 8u ? 'd' : 's';
    out[at++] = (char)('0' + (i & 7u));
    at = put_text(out, at, end);
    out[at] = 0;
}

// t<N> into out.
static void sub_name(char* out, u32 id) {
    out[0] = 't';
    out[put_number(out, 1, id)] = 0;
}

// ---------------------------------------------------------------- the journal

static void state_words(u32* w) {
    w[0] = ts.next;
    w[1] = ts.copy_to;
    w[2] = ts.copy_from;
    w[3] = ts.seen;
    w[4] = ts.fresh;
    w[5] = ts.fresh_was;
    for (u32 i = 0; i < (u32)SLOTS; ++i) {
        w[6u + i] = ts.holder[i];
        w[22u + i] = ts.hash[i];
    }
}

static void words_state(const u32* w) {
    ts.next = w[0];
    ts.copy_to = w[1];
    ts.copy_from = w[2];
    ts.seen = w[3];
    ts.fresh = w[4];
    ts.fresh_was = w[5];
    for (u32 i = 0; i < (u32)SLOTS; ++i) {
        ts.holder[i] = w[6u + i];
        ts.hash[i] = w[22u + i];
    }
}

// The check of a journal line: FNV-1a over the bytes of seq and its words.
static u32 words_check(u32 seq, const u32* w, u32 words) {
    u32 h = 2166136261u;
    for (u32 k = 0; k <= words; ++k) {
        u32 v = k == 0u ? seq : w[k - 1u];
        for (u32 b = 0; b < 4u; ++b) {
            h = (h ^ (v & 255u)) * 16777619u;
            v >>= 8;
        }
    }
    return h;
}

// 1 while a word differs from what the newer journal file holds.
static int state_open() {
    if (ts.put_version != (u32)STATE_VERSION) return 1;
    u32 w[WORDS];
    state_words(w);
    for (u32 k = 0; k < (u32)WORDS; ++k)
        if (w[k] != ts.put[k]) return 1;
    return 0;
}

// The journal written when a word changed, into the older of its two files: at most once a frame, and in none that
// wrote another file. Version 9's journal stays until what it left half moved is taken over.
static void state_flush() {
    if (ts.filed || ts.mig_id || !state_open()) return;
    ts.filed = 1;
    u32 w[WORDS];
    state_words(w);
    u32 seq = ts.seq + 1u;
    char* t = ts.file;
    u32 at = put_number(t, 0, (u32)STATE_VERSION);
    t[at++] = ' ';
    at = put_number(t, at, seq);
    for (u32 k = 0; k < (u32)WORDS; ++k) {
        t[at++] = ' ';
        at = put_number(t, at, w[k]);
    }
    t[at++] = ' ';
    at = put_number(t, at, words_check(seq, w, (u32)WORDS));
    t[at++] = '\n';
    int answer = op1f_write(&op1f_card_tape_recall, (unsigned)FOLDER, JOURNAL[ts.turn & 1u], t, at);
    if (answer == (int)at) {
        state_words(ts.put);
        ts.put_version = (u32)STATE_VERSION;
        ts.seq = seq;
        ts.turn ^= 1u;
        return;
    }
    if (++ts.state_faults <= (u32)FAULTS_SAID && may_say())
        op1f_log(2, LOG_FILE, 20, "tape sounds: %s not written (answer %d), again at the next frame", JOURNAL[ts.turn & 1u], answer);
}

// 1 when a call that writes a file may be made in this frame, which it then has alone; the journal goes first.
static int may_file() {
    if (ts.filed) return 0;
    if (state_open() && !ts.mig_id) {
        state_flush();
        return 0;
    }
    ts.filed = 1;
    return 1;
}

// A journal line (version 4, or 9's version 3): its words into w, seq into *seq; the version, 0 when not in order.
static u32 state_parse(const char* p, u32* w, u32* seq) {
    u32 version = 0;
    p = take_number(skip(p), &version);
    if (!p || (version != 3u && version != (u32)STATE_VERSION)) return 0;
    u32 n = version == 3u ? (u32)V3_WORDS : (u32)WORDS, v[WORDS + 2u];
    for (u32 k = 0; k < n + 2u; ++k) {
        if (*p != ' ') return 0;
        while (*p == ' ') ++p;
        p = take_number(p, &v[k]);
        if (!p) return 0;
    }
    if (*skip(p) != 0) return 0;
    *seq = v[0];
    for (u32 k = 0; k < n; ++k) w[k] = v[k + 1u];
    if (v[n + 1u] != words_check(v[0], w, n)) return 0;
    return w[version == 3u ? 1u : 0u] ? version : 0u;
}

// A journal file read: its version, 0 missing or not in order, -1 not known now.
static int journal_read(u32 f, u32* w, u32* seq) {
    int got = op1f_read(&op1f_card_tape_recall, (unsigned)FOLDER, JOURNAL[f], ts.file, (unsigned)FILE_ROOM - 1u);
    if (got == OP1F_NO_FILE || got == OP1F_TOO_LARGE) return 0;
    if (got < 0) {
        if (!ts.said_read) {
            ts.said_read = 1;
            if (may_say()) op1f_log(2, LOG_FILE, 13, "tape sounds: %s not read (answer %d): again at the next frame", JOURNAL[f], got);
        }
        return -1;
    }
    ts.file[got] = 0;
    return (int)state_parse(ts.file, w, seq);
}

// Version 9's words: the slots that hold their owner's sounds are taken as changed ones of its (hash 0, so that the
// first look keeps them); what a switch cut short left in a set's folder is taken out of that set (mig_).
static void state_of_9(const u32* w) {
    u32 owner = w[0], step = w[7], src = w[10], how = w[11], given = w[12], owed = w[13];
    ts.next = w[1];
    ts.copy_to = w[2];
    ts.copy_from = w[3];
    ts.seen = w[4];
    ts.fresh = w[5];
    ts.fresh_was = w[6];
    u32 here = (u32)ALL_SLOTS & ~owed;
    if (owner && owed) {
        ts.mig_id = owner;
        ts.mig_mask = owed;
    }
    if (step == (u32)V3_GIVE) {
        here = (u32)ALL_SLOTS & ~given;
        ts.mig_id = given ? owner : 0u;
        ts.mig_mask = given;
    } else if (step == (u32)V3_LOAD) {
        here = how == (u32)V3_TAKE ? given : 0u;
        ts.mig_id = how == (u32)V3_TAKE ? src : 0u;
        ts.mig_mask = (u32)ALL_SLOTS & ~given;
    }
    for (u32 i = 0; i < (u32)SLOTS; ++i) {
        u32 b = 1u << i;
        ts.holder[i] = owner && (here & b) ? owner : 0u;
        ts.hash[i] = 0;
        if (!ts.holder[i]) ts.adopt |= b;
    }
    ts.who = owner;
}

// Once: 1 when done. The newer valid journal file, or, with none, ids from past the folders there are and no slot known.
static int state_read() {
    u32 w[2][WORDS], seq[2] = { 0, 0 };
    int v[2];
    for (u32 f = 0; f < 2u; ++f) {
        v[f] = journal_read(f, w[f], &seq[f]);
        if (v[f] < 0) return 0;
    }
    if (v[0] || v[1]) {
        u32 f = v[0] && (!v[1] || seq[0] > seq[1]) ? 0u : 1u;
        ts.seq = seq[f];
        ts.turn = f ^ 1u;
        if (v[f] == 3) {
            state_of_9(w[f]);
        } else {
            words_state(w[f]);
            state_words(ts.put);
            ts.put_version = (u32)STATE_VERSION;
            ts.who = ts.seen;
        }
        if (may_say())
            op1f_log(3, LOG_FILE, 10, "tape sounds: %s (version %d, seq %u): next id %u, last tape %u, changes kept for %u, copy %u of %u, half moved %x of %u", JOURNAL[f],
                     v[f], ts.seq, ts.next, ts.seen, ts.who, ts.copy_to, ts.copy_from, ts.mig_mask, ts.mig_id);
        return 1;
    }
    u32 most = 0;
    for (u32 turn = 0; turn < 2u; ++turn) {
        if (turn && !&op1f_sub_folders_1) break;
        int names = turn ? op1f_folders(&op1f_card_tape_recall, (unsigned)FOLDER, ts.list, (unsigned)LIST_ROOM)
                         : op1f_list(&op1f_card_tape_recall, (unsigned)FOLDER, ts.list, (unsigned)LIST_ROOM);
        if (names < 0) {
            if (!ts.said_list) {
                ts.said_list = 1;
                if (may_say()) op1f_log(2, LOG_FILE, 14, "tape sounds: the folder not listed (answer %d): again at the next frame", names);
            }
            return 0;
        }
        const char* p = ts.list;
        for (int k = 0; k < names; ++k) {
            u32 id = 0;
            if (p[0] == 't' && take_number(p + 1, &id) && id > most && id < (u32)ID_MOST) most = id;
            while (*p) ++p;
            ++p;
        }
    }
    ts.next = most + 1u;
    ts.adopt = (u32)ALL_SLOTS;
    if (may_say()) op1f_log(3, LOG_FILE, 11, "tape sounds: no journal: next id %u, the sounds playing are no tape's", ts.next);
    return 1;
}

// ---------------------------------------------------------------- the tape's id (version 1's)

// The keeps ask's `changed`: the tape's loads and saves; a slot given a sound, by our own load or by hand.
extern "C" void tape_sounds_part_changed(unsigned where, unsigned which, unsigned how) OP1F_NAMED("tape_sounds_part_changed");
extern "C" void tape_sounds_part_changed(unsigned where, unsigned which, unsigned how) {
    if (how > 31u) return;
    if (where == (unsigned)OP1F_KEEP_TAPE) {
        if (which != 0) return;
        ts.told |= 1u << how;                             // OP1F_KEPT_SAVED among them
        if (how == (unsigned)OP1F_KEPT_LOADED || how == (unsigned)OP1F_KEPT_MADE) ts.last_load = how;   // of two loads in one frame, the later counts
        return;
    }
    if ((where != (unsigned)OP1F_KEEP_SYNTH && where != (unsigned)OP1F_KEEP_DRUM) || which > 7u) return;
    if (how != (unsigned)OP1F_KEPT_LOADED && how != (unsigned)OP1F_KEPT_ENGINE) return;
    u32 b = 1u << (which + (where == (unsigned)OP1F_KEEP_DRUM ? 8u : 0u));
    if (!(ts.asked & b)) ts.user |= b;
    else if (how == (unsigned)OP1F_KEPT_LOADED) ts.loaded |= b;
}

static int files_on() {
    return op1f_option(&op1f_card_tape_recall, (unsigned)OPTION_FILES) > 0;
}

// The id out of the value's text {"id":N,"version":1} (members in any order, others of whole numbers left alone): N,
// or 0 when the text is no such value.
static u32 read_id(const char* t) {
    u32 id = 0, version = (u32)KEPT_VERSION;
    const char* p = skip(t);
    if (*p != '{') return 0;
    p = skip(p + 1);
    if (*p == '}') return 0;
    for (;;) {
        if (*p != '"') return 0;
        const char* name = ++p;
        while (*p && *p != '"') ++p;
        if (*p != '"') return 0;
        u32 n = (u32)(p - name);
        p = skip(p + 1);
        if (*p != ':') return 0;
        p = skip(p + 1);
        u32 v = 0;
        p = take_number(p, &v);
        if (!p || *p == '.' || *p == 'e' || *p == 'E') return 0;
        if (same(name, n, "id")) id = v;
        else if (same(name, n, "version")) version = v;
        p = skip(p);
        if (*p == ',') {
            p = skip(p + 1);
            continue;
        }
        if (*p != '}' || *skip(p + 1) != 0) return 0;
        break;
    }
    if (version != (u32)KEPT_VERSION || id > (u32)ID_MOST) return 0;
    return id;
}

static void text_value(u32 id) {
    u32 at = put_text(ts.text, 0, "{\"id\":");
    at = put_number(ts.text, at, id);
    at = put_text(ts.text, at, ",\"version\":1}");
    ts.text[at] = 0;
}

// A tape load told: its value read (OP1F_NOT_NOW: again at the next frame), its id taken, given back (an id cut off
// by the power at the first read since the start) or a new one given.
static u32 brought_path(char* out, u32 place, const char* name);
static void ids_frame();
static void tape_loaded() {
    if (files_on() && !ts.place && ts.ids_pass < 3u) {                        // its place first: a tape the computer brought gets an id of its own
        ids_frame();
        return;
    }
    int got = op1f_value_get(&op1f_card_tape_recall, (unsigned)OP1F_KEEP_TAPE, 0, KEPT, ts.text, (unsigned)TEXT_ROOM);
    if (got == OP1F_NOT_NOW) return;
    u32 made = ts.load_waits == 2u, newcomer = 0;
    if (ts.place && !made) {
        char path[PATH_ROOM];
        brought_path(path, ts.place - 1u, "new");
        newcomer = LOOK_FILE_SIZE(path) >= 0 ? 1u : 0u;
    }
    ts.bring = ts.place ? 1u : 0u;
    ts.bring_at = 0;
    ts.bring_made = made;
    u32 first = !ts.first_read;
    ts.load_waits = 0;
    ts.first_read = 1;
    if (got < 0 && got != OP1F_NO_FILE && got != OP1F_TOO_LARGE) {
        if (!ts.said_get) {
            ts.said_get = 1;
            if (may_say()) op1f_log(2, LOG_FILE, 30, "tape sounds: the tape's id not read (answer %d): its sounds left alone", got);
        }
        return;
    }
    u32 read = got >= 0 ? read_id(ts.text) : 0u;
    if (ts.fresh && read == ts.fresh) {                   // the tape's file holds the id just given
        ts.fresh = 0;
        ts.fresh_was = 0;
    }
    u32 id;
    if (first && !made && ts.fresh && ts.seen == ts.fresh && read == ts.fresh_was) {
        id = ts.fresh;                                    // the power went before the tape's file had its id: given again
        ts.tape = id;
        ts.set_new = 0;
        if (may_say()) op1f_log(3, LOG_FILE, 35, "tape sounds: the tape reads %u, its id %u not yet in its file at the last stop: id %u set again", read, id, id);
    } else if (read && !made && !newcomer) {                           // a tape switched to, with its id
        id = read;
        ts.tape = id;
        if (id >= ts.next) {                              // a journal remade from the folder never gives an id a tape has
            ts.next = id + 1u;
        }
        ts.set_new = 0;
    } else {                                              // a new id: next + 1, fresh, on disk before the value is set
        id = ts.next;
        ts.next = id + 1u;
        if (made && read) {                               // a copy of the tape `read`
            ts.copy_to = id;
            ts.copy_from = read;
        }
        ts.fresh = id;
        ts.fresh_was = read;
        ts.set_new = 1;
        if (may_say()) {
            if (made && read) op1f_log(3, LOG_FILE, 31, "tape sounds: a copy of tape %u: id %u", read, id);
            else if (made) op1f_log(3, LOG_FILE, 32, "tape sounds: a new tape: id %u", id);
            else if (newcomer) op1f_log(3, LOG_FILE, 38, "tape sounds: a tape from the computer (it reads %u): id %u", read, id);
            else op1f_log(3, LOG_FILE, 33, "tape sounds: a tape without an id (answer %d): id %u", got, id);
        }
    }
    ts.seen = id;
    ts.set_id = id;
    ts.set_waits = 1;
    state_flush();
}

// The tape's value set after every load (OP1F_NOT_NOW: again at the next frame; another error: said once, the tape's
// id stays as read or 0). A new id waits for state.txt to hold next and fresh.
static void tape_set() {
    if (ts.set_new) {
        state_flush();
        if (state_open()) return;
    }
    text_value(ts.set_id);
    int answer = op1f_value_set(&op1f_card_tape_recall, (unsigned)OP1F_KEEP_TAPE, 0, KEPT, ts.text);
    if (answer == OP1F_NOT_NOW) return;
    ts.set_waits = 0;
    ts.set_new = 0;
    if (answer != 0) {
        if (!ts.said_set) {
            ts.said_set = 1;
            if (may_say()) op1f_log(2, LOG_FILE, 34, "tape sounds: id %u not kept with the tape (answer %d): the tape taken as %u", ts.set_id, answer, ts.tape);
        }
        return;
    }
    ts.tape = ts.set_id;
}

// The tape loaded stands beside another one, `loads` told in this frame or not: nothing is read or set, and `tape` stays
// the last ordinary tape. When that one's id was not read, or not set yet (the base refuses a set while a load is untold:
// what was read may be this tape's value already), or this one was first taken for an ordinary tape (its word came late):
// the tape known before it. At a start: the last tape the journal names.
extern "C" unsigned tape_sounds_part_read(unsigned* id) OP1F_NAMED("tape_sounds_part_read");
static void tape_aside(u32 loads) {
    if (ts.aside && !loads) return;
    tidy_back();
    if (!ts.first_read) {
        unsigned own = 0;
        ts.first_read = 1;
        (void)tape_sounds_part_read(&own);
        ts.tape = ts.seen;
    } else if (!loads || !ts.tape || ts.set_waits) {
        ts.tape = ts.seen = ts.was;
    }
    ts.load_waits = 0;
    ts.set_waits = 0;
    ts.set_new = 0;
    ts.aside = 1;
    if (ts.said_aside) return;
    ts.said_aside = 1;
    if (may_say())
        op1f_log(3, LOG_FILE, 36, "tape sounds: the tape loaded stands beside another one: nothing stored or given for it, the last tape %u (said once a start)", ts.tape);
}

static void tape_told() {
    u32 bits = ts.told;
    ts.told = 0;
    if (tape_recall_aside()) {
        tape_aside(bits & ((1u << OP1F_KEPT_LOADED) | (1u << OP1F_KEPT_MADE)));
        return;
    }
    if (ts.aside) {                                       // another tape; or, with no load told, the same one, ordinary from now on
        ts.aside = 0;
        bits = (bits & ((1u << OP1F_KEPT_LOADED) | (1u << OP1F_KEPT_MADE))) | 1u << OP1F_KEPT_LOADED;   // a SAVED beside it is the tape aside's
    }
    if ((bits & (1u << OP1F_KEPT_SAVED)) && ts.fresh && ts.tape == ts.fresh && !ts.set_waits) {
        ts.fresh = 0;                                     // the tape's file was written with its id
        ts.fresh_was = 0;
    }
    if (bits & ((1u << OP1F_KEPT_LOADED) | (1u << OP1F_KEPT_MADE))) {
        tidy_back();
        ts.load_waits = ts.last_load == (u32)OP1F_KEPT_MADE ? 2u : 1u;
        ts.place = 0;
        ts.ids_at = ts.ids_pass = 0;
        ts.set_waits = 0;
        ts.set_new = 0;
        if (ts.tape) ts.was = ts.tape;
        ts.tape = 0;                                      // not known until its value is read
    }
    if (ts.load_waits && !ts.copy_to) tape_loaded();          // a copy's files first
    if (ts.set_waits) tape_set();
}

// For save_mod.cpp: the ordinary tape loaded, or while one aside is loaded the one whose sounds play (0 not known).
extern "C" unsigned tape_sounds_part_tape(void) OP1F_NAMED("tape_sounds_part_tape");
extern "C" unsigned tape_sounds_part_tape(void) {
    return ts.tape;
}

// For save_mod.cpp: the id the loaded tape's value holds now into *id (0 for none): 1, or 0 when it is not to be had yet.
extern "C" unsigned tape_sounds_part_read(unsigned* id) {
    int got = op1f_value_get(&op1f_card_tape_recall, (unsigned)OP1F_KEEP_TAPE, 0, KEPT, ts.text, (unsigned)TEXT_ROOM);
    if (got == OP1F_NOT_NOW) return 0;
    *id = got >= 0 ? read_id(ts.text) : 0u;
    return 1;
}

// For save_mod.cpp, on base 83: the id the tape of a place of the unit's list holds into *id (0 for none, or a place not to be
// read): 1, or 0 when it is not to be had yet.
extern "C" int tape_sounds_part_at(unsigned place, unsigned* id) OP1F_NAMED("tape_sounds_part_at");
extern "C" int tape_sounds_part_at(unsigned place, unsigned* id) {
    int got = op1f_tape_place(&op1f_card_tape_recall, place, KEPT, 0, ts.text, (unsigned)TEXT_ROOM);
    if (got == OP1F_NOT_NOW) return 0;
    *id = got > 0 ? read_id(ts.text) : 0u;
    return 1;
}

// For save_mod.cpp: t<id>/ into `out`; answers its length (a file of the tape's set folder begins so).
extern "C" unsigned tape_sounds_part_folder(char* out, unsigned id) OP1F_NAMED("tape_sounds_part_folder");
extern "C" unsigned tape_sounds_part_folder(char* out, unsigned id) {
    out[0] = 't';
    u32 at = put_number(out, 1, id);
    out[at++] = '/';
    return at;
}

// ---------------------------------------------------------------- the settings

// A list's choice; one not to be had is the list's first setting.
static u32 choice(u32 option, u32 first) {
    int c = op1f_option(&op1f_card_tape_recall, option);
    return c < 0 ? first : (u32)c;
}

// The slot in use: 0 to 7 the synth's, 8 to 15 the drum's.
static u32 slot_in_use() {
    return RD32(INSTRUMENT) ? 8u + (RD32(SHOWN_DRUM) & 7u) : RD32(SHOWN_SYNTH) & 7u;
}

// The notes ask's `note`, on whatever thread asks for the note: the slot in use is marked, a word of its own, and no more.
extern "C" void tape_sounds_part_note(const Op1fNote* event) OP1F_NAMED("tape_sounds_part_note");
extern "C" void tape_sounds_part_note(const Op1fNote* event) {
    if (event->what != (unsigned)OP1F_NOTE_BEGINS || event->host > 1u) return;
    ts.noted[event->host ? 8u + (RD32(SHOWN_DRUM) & 7u) : RD32(SHOWN_SYNTH) & 7u] = 1;
}

// The marks taken: for the tape opened. While a tape's load is under way they wait, and count for the new one; with PER
// TAPE off they count for none. A mark made between the look and its clearing is of the same slot, so none is lost.
static void notes_take(u32 on) {
    if (on && (!ts.tape || ts.load_waits || ts.own_tape != ts.tape)) return;
    if (!on) ts.played = 0;
    for (u32 i = 0; i < (u32)SLOTS; ++i) {
        if (!ts.noted[i]) continue;
        ts.noted[i] = 0;
        if (on) ts.played |= 1u << i;
    }
}

// The slots the tape opened is to keep by SAVE SLOTS and does not yet (a changed one is kept in any case).
static u32 to_keep() {
    u32 save = choice((u32)OPTION_SAVE, (u32)SAVE_ALL);
    u32 slots = save >= (u32)SAVE_ALL ? (u32)ALL_SLOTS : ts.played;
    for (u32 i = 0; i < (u32)SLOTS; ++i)                  // one whose recording is another tape's still: once that has its copy
        if ((ts.raws & (1u << i)) && ts.raw_who[i] != ts.own_tape) slots &= ~(1u << i);
    return slots & ~ts.own;
}

// The unit's background worker has nothing to do: the slots' files are written.
static int worker_idle() {
    return RD32(WORKER_NEXT) == RD32(WORKER_FREE) && !RD32(WORKER_JOB);
}

// The note "sounds" is for the settings that work on their own at a tape change: every slot loaded, or every one kept.
static u32 note_wanted() {
    return choice((u32)OPTION_LOAD, (u32)LOAD_ALL) == (u32)LOAD_ALL || choice((u32)OPTION_SAVE, (u32)SAVE_ALL) >= (u32)SAVE_ALL;
}

// The slots that hold another sound than the one the tape opened keeps.
static u32 pending() {
    u32 slots = 0;
    for (u32 i = 0; i < (u32)SLOTS; ++i)
        if (ts.holder[i] != ts.own_tape) slots |= 1u << i;
    return slots & ts.own & ~ts.user;
}

// ---------------------------------------------------------------- files

static int per_tape_on() {
    return op1f_option(&op1f_card_tape_recall, (unsigned)OPTION_PER_TAPE) != 0;   // below 0 taken as on
}

// t<id>/synth_K or drum_K and `end`, behind `root` ("" for the base's calls, ROOT for the firmware's).
static void sound_name(char* out, const char* root, u32 id, u32 i, const char* end) {
    u32 at = put_text(out, 0, root);
    out[at++] = 't';
    at = put_number(out, at, id);
    out[at++] = '/';
    at = put_text(out, at, i >= 8u ? "drum_" : "synth_");
    out[at++] = (char)('0' + (i & 7u));
    out[put_text(out, at, end)] = 0;
}

// The unit's own recording file of a slot.
static void unit_raw(char* out, u32 i) {
    u32 at = put_text(out, 0, i >= 8u ? "user/audio/drum/drum_" : "user/audio/synth/synth_");
    out[at++] = (char)('0' + (i & 7u));
    out[put_text(out, at, ".raw")] = 0;
}

static void copy_text(char* out, const char* text) {
    out[put_text(out, 0, text)] = 0;
}

static void fault(const char* what, const char* name, int answer) {
    ts.again_at = ts.live + (u32)AGAIN_MS;
    if (++ts.state_faults <= (u32)FAULTS_SAID && may_say())
        op1f_log(2, LOG_FILE, 21, "tape sounds: %s %s (answer %d): again in ten seconds", name, what, answer);
}

// ---------------------------------------------------------------- the copies, on the unit's background worker

static char io_piece[IO_BYTES] __attribute__((aligned(32)));

static void io_close() {
    if (ts.io.from >= 0) STOCK_CLOSE(ts.io.from);
    if (ts.io.to >= 0) STOCK_CLOSE(ts.io.to);
    ts.io.from = ts.io.to = -1;
}

static void io_copy_from_start() {
    ts.io.at = 0;
    ts.io.on = IO_COPY;
}

// A few pieces of the file at hand, on the worker's thread. A comparison that finds a difference turns into the copy.
static void io_job(u32) {
    u32 half = (u32)IO_BYTES / 2u;
    for (u32 n = 0; n < (u32)IO_PIECES; ++n) {
        u32 same = ts.io.on == (u32)IO_SAME, left = ts.io.size - ts.io.at, most = same ? half : (u32)IO_BYTES;
        u32 want = left < most ? left : most;
        if (!want) {
            io_close();
            ts.io.on = IO_DONE;
            break;
        }
        if (ts.io.from < 0) {
            ts.io.from = STOCK_OPEN(ts.io.source, "rb");
            ts.io.to = STOCK_OPEN(same ? ts.io.target : ts.io.part, same ? "rb" : "w+b");
        }
        u32 good = ts.io.from >= 0 && ts.io.to >= 0 && STOCK_READ(io_piece, 1, want, ts.io.from) == (int)want;
        if (good && same) {
            u32 equal = STOCK_READ(io_piece + half, 1, want, ts.io.to) == (int)want;
            for (u32 k = 0; equal && k < want; k += 4u)
                if (*(const u32*)(io_piece + k) != *(const u32*)(io_piece + half + k)) equal = k + 4u > want;   // the last word's tail is the next compare's
            if (equal && (want & 3u))
                for (u32 k = want & ~3u; k < want; ++k)
                    if (io_piece[k] != io_piece[half + k]) equal = 0;
            if (!equal) {
                io_close();
                io_copy_from_start();
                continue;
            }
        } else if (good) {
            good = STOCK_WRITE(io_piece, 1, want, ts.io.to) == (int)want;
        }
        if (!good) {
            io_close();
            ts.io.on = IO_FAILED;
            break;
        }
        ts.io.at += want;
    }
    ts.io.running = 0;
}

// The engine started on io.source and io.target, of `size` bytes: compared first when the target has that size.
static void io_begin(u32 size) {
    ts.io.size = size;
    ts.io.from = ts.io.to = -1;
    copy_text(ts.io.part, "user/pf/tape sounds/now/part");
    STOCK_MAKE_FOLDERS("user/pf/tape sounds/now/");
    ts.io.at = 0;
    ts.io.on = LOOK_FILE_SIZE(ts.io.target) == (int)size ? IO_SAME : IO_COPY;
}

// A frame of the engine: 0 under way, 1 the target holds the source, -1 it failed.
static int io_frame() {
    if (ts.io.running) return 0;
    if (ts.io.on == (u32)IO_COPY || ts.io.on == (u32)IO_SAME) {
        ts.io.running = 1;
        STOCK_POST(0, 0, io_job);
        return 0;
    }
    int done = ts.io.on == (u32)IO_DONE ? 1 : -1;
    ts.io.on = IO_NONE;
    if (LOOK_FILE_SIZE(ts.io.source) != (int)ts.io.size) done = -1;     // the unit wrote it meanwhile
    if (done > 0 && LOOK_FILE_SIZE(ts.io.part) >= 0) {
        done = LOOK_FILE_SIZE(ts.io.part) == (int)ts.io.size && STOCK_RENAME(ts.io.part, ts.io.target) ? 1 : -1;
        ++ts.copies;
    }
    if (done < 0) STOCK_REMOVE(ts.io.part);
    return done;
}

// ---------------------------------------------------------------- a set's text

static u32 hash_of(const char* p, u32 n) {
    u32 h = 2166136261u;
    for (u32 k = 0; k < n; ++k) h = (h ^ (u32)(unsigned char)p[k]) * 16777619u;
    return h ? h : 1u;                                    // 0 is no hash
}

// The end of a text in quotes that begins at t[at].
static u32 text_end(const char* t, u32 at, u32 n) {
    for (++at; at < n && t[at] != '"'; ++at)
        if (t[at] == '\\') ++at;
    return at;
}

// The eight objects of the set in ts.list: 1 when there are eight.
static int set_split(u32 n) {
    const char* t = ts.list;
    u32 depth = 0;
    ts.elements = 0;
    for (u32 k = 0; k < n; ++k) {
        char c = t[k];
        if (c == '"') {
            k = text_end(t, k, n);
        } else if (c == '{' || c == '[') {
            if (depth == 1u) {
                if (c != '{' || ts.elements >= 8u) return 0;
                ts.at[ts.elements] = k;
            }
            ++depth;
        } else if (c == '}' || c == ']') {
            if (!depth) return 0;
            if (--depth == 1u) {
                ts.length[ts.elements] = k + 1u - ts.at[ts.elements];
                ++ts.elements;
            }
        }
    }
    return depth == 0 && ts.elements == 8u;
}

// 1 when ts.list holds a list of one whole object that says its type.
static int one_sound(u32 n) {
    const char* t = ts.list;
    u32 depth = 0, objects = 0, typed = 0;
    for (u32 k = 0; k < n; ++k) {
        char c = t[k];
        if (c == '"') {
            u32 end = text_end(t, k, n);
            if (depth == 2u && same(t + k + 1, end - k - 1u, "type")) typed = 1;
            k = end;
        } else if (c == '{' || c == '[') {
            if (depth == 1u && c == '{') ++objects;
            if (!depth && k) return 0;
            ++depth;
        } else if (c == '}' || c == ']') {
            if (!depth) return 0;
            --depth;
        } else if ((unsigned char)c < 9u) {
            return 0;
        }
    }
    return !depth && objects == 1u && typed;
}

// 1 when the sound at t has a recording: its own member type is "sampler" (synth) or "drum".
static int recorded(const char* t, u32 n, u32 drum) {
    u32 depth = 0;
    for (u32 k = 0; k < n; ++k) {
        char c = t[k];
        if (c == '{' || c == '[') ++depth;
        else if (c == '}' || c == ']') --depth;
        if (c != '"') continue;
        u32 end = text_end(t, k, n);
        if (depth == 1u && same(t + k + 1, end - k - 1u, "type")) {
            u32 p = end + 1u;
            while (p < n && (t[p] == ' ' || t[p] == ':' || t[p] == '\n' || t[p] == '\t' || t[p] == '\r')) ++p;
            if (p >= n || t[p] != '"') return 0;
            return same(t + p + 1, text_end(t, p, n) - p - 1u, drum ? "drum" : "sampler");
        }
        k = end;
    }
    return 0;
}

// ---------------------------------------------------------------- version 9's whole sets taken apart

static void take_begin(u32 id, u32 mask) {
    ts.take_id = id;
    ts.take_mask = mask;
    ts.take_kind = 0;
    ts.take_open = 0;
}

// A sound a frame out of t<take_id>/synth_slots.json, then drum_slots.json; then the marker and the two files go.
static void take_frame() {
    char name[NAME_ROOM];
    if (ts.take_kind < 2u) {
        set_name(name, ts.take_id, ts.take_kind);
        if (!ts.take_open) {
            u32 at = 0;
            while (name[at]) ++at;
            name[put_text(name, at, ".json")] = 0;
            int got = op1f_read(&op1f_card_tape_recall, (unsigned)FOLDER, name, ts.list, (unsigned)LIST_ROOM);
            if (got == OP1F_NOT_NOW) return;
            if (got <= 0 || !set_split((u32)got)) {
                if (got != OP1F_NO_FILE) fault("is no set", name, got);
                ++ts.take_kind;
                return;
            }
            ts.take_open = 1;
            ts.take_at = 0;
            return;
        }
        for (; ts.take_at < 8u; ++ts.take_at) {
            u32 i = ts.take_kind * 8u + ts.take_at;
            if (!(ts.take_mask & (1u << i))) continue;
            if (!may_file()) return;
            sound_name(name, "", ts.take_id, i, ".json");
            int answer = op1f_write(&op1f_card_tape_recall, (unsigned)FOLDER, name, ts.list + ts.at[ts.take_at], ts.length[ts.take_at]);
            if (answer != (int)ts.length[ts.take_at]) {
                fault("not written", name, answer);
                return;                                   // the set stays, and is begun again
            }
            ++ts.take_at;
            return;
        }
        ++ts.take_kind;
        ts.take_open = 0;
        return;
    }
    if (!may_file()) return;
    if (ts.take_kind == 2u) {
        mark_name(name, ts.take_id);
    } else {
        set_name(name, ts.take_id, ts.take_kind - 3u);
        u32 at = 0;
        while (name[at]) ++at;
        name[put_text(name, at, ".json")] = 0;
    }
    int answer = op1f_remove(&op1f_card_tape_recall, (unsigned)FOLDER, name);
    if (answer == OP1F_NOT_NOW) return;
    if (++ts.take_kind < 5u) return;
    if (may_say()) op1f_log(3, LOG_FILE, 16, "tape sounds: tape %u's set of version 9 taken apart, slots %x", ts.take_id, ts.take_mask);
    if (ts.take_id == ts.mig_id) ts.mig_id = 0;
    ts.take_id = 0;
}

// ---------------------------------------------------------------- the tape loaded: what it keeps

// The sounds of the tape loaded, by the names in its folder (a copy's: its original's, until they are copied).
static void tape_open(u32 id) {
    char name[NAME_ROOM];
    u32 src = ts.copy_to == id ? ts.copy_from : id, sets = 0;
    sub_name(name, src);
    int n = op1f_list_in(&op1f_card_tape_recall, (unsigned)FOLDER, name, ts.list, (unsigned)LIST_ROOM);
    if (n == OP1F_NOT_NOW) return;
    if (n < 0 && n != OP1F_NO_FILE) {
        fault("not listed", name, n);
        return;
    }
    ts.own = 0;
    const char* p = ts.list;
    for (int k = 0; k < n; ++k) {
        u32 drum = p[0] == 'd' ? 1u : 0u;
        const char* q = p + (drum ? 5 : 6);
        if (same(p, drum ? 5u : 6u, drum ? "drum_" : "synth_") && *q >= '0' && *q <= '7' && same_text(q + 1, ".json")) ts.own |= 1u << (drum * 8u + (u32)(*q - '0'));
        else if (same_text(p, "synth_slots.json") || same_text(p, "drum_slots.json")) sets = 1;
        while (*p) ++p;
        ++p;
    }
    if (sets) {
        char path[PATH_ROOM];
        mark_name(path + put_text(path, 0, ROOT), src);
        if (LOOK_FILE_SIZE(path) >= 0) {
            take_begin(src, (u32)ALL_SLOTS);
            return;                                       // looked at again once it is taken apart
        }
    }
    ts.src = src;
    ts.own_tape = id;
    if (src != id) {
        for (u32 i = 0; i < (u32)SLOTS; ++i)
            if (ts.holder[i] == src) ts.holder[i] = id;   // the same sound
        ts.copy_mask = ts.own;
        ts.copy_part = 0;
    }
    u32 active = 1u << slot_in_use();
    if (ts.open_id != id) ts.played = 0;
    ts.open_id = id;
    ts.keep_first = 1;
    ts.copied = 0;
    ts.bulk = 0;
    if (per_tape_on()) {                                  // what is loaded now, by LOAD SLOTS and ACTIVE SOUND
        u32 all = choice((u32)OPTION_LOAD, (u32)LOAD_ALL) == (u32)LOAD_ALL, turns = choice((u32)OPTION_ACTIVE, (u32)ACTIVE_SWITCH) == (u32)ACTIVE_SWITCH;
        ts.bulk = pending() & ((all ? ~active : 0u) | (turns ? active : 0u));
        u32 keep = to_keep() | (src != id ? ts.copy_mask : 0u);
        if (all ? ts.bulk | keep : note_wanted() ? keep : 0u) {
            ts.note = 1;
            ts.note_at = ts.live;
        }
    }
    if (may_say()) op1f_log(3, LOG_FILE, 41, "tape sounds: tape %u keeps the slots %x (bit 0 synth 1, bit 8 drum 1)%s", id, ts.own, src != id ? ", its original's" : "");
}

// A copied tape's files, one after the other: a sound's recording, then the sound. One changed on the copy since is left.
static void copy_frame() {
    if (ts.io.on) {
        int done = io_frame();
        if (!done) return;
        if (done < 0) {
            fault("not copied", ts.io.target, done);
            return;
        }
        ++ts.copy_part;
        return;
    }
    if (!ts.copy_mask) {
        if (may_say()) op1f_log(3, LOG_FILE, 42, "tape sounds: tape %u has its own copy of tape %u's sounds", ts.copy_to, ts.copy_from);
        ts.src = ts.copy_to;
        ts.copy_to = ts.copy_from = 0;
        return;
    }
    u32 i = 0;
    while (!(ts.copy_mask & (1u << i))) ++i;
    sound_name(ts.io.target, ROOT, ts.copy_to, i, ".json");
    if (ts.copy_part > 1u || LOOK_FILE_SIZE(ts.io.target) >= 0) {
        ts.copy_mask &= ~(1u << i);
        ts.copy_part = 0;
        return;
    }
    if (!ts.copy_part) sound_name(ts.io.target, ROOT, ts.copy_to, i, ".raw");
    sound_name(ts.io.source, ROOT, ts.copy_from, i, ts.copy_part ? ".json" : ".raw");
    int size = LOOK_FILE_SIZE(ts.io.source);
    if (size <= 0) {
        ++ts.copy_part;
        return;
    }
    char folder[PATH_ROOM];
    u32 at = put_text(folder, 0, ROOT);
    folder[at++] = 't';
    at = put_number(folder, at, ts.copy_to);
    folder[at++] = '/';
    folder[at] = 0;
    STOCK_MAKE_FOLDERS(folder);
    io_begin((u32)size);
}

// ---------------------------------------------------------------- IMPORT/EXPORT (tape_files.cpp serves the disk mode)

// in<place>/ and `name`, on the unit's disk: what the computer brought for the tape at a place. Its length.
static u32 brought_path(char* out, u32 place, const char* name) {
    u32 at = put_text(out, 0, ROOT);
    at = put_text(out, at, "in");
    out[at++] = (char)('0' + place);
    out[at++] = '/';
    at = put_text(out, at, name);
    out[at] = 0;
    return at;
}

static u32 brought_sound(char* out, u32 place, u32 i, const char* end) {
    u32 at = brought_path(out, place, i >= 8u ? "drum_" : "synth_");
    out[at++] = (char)('1' + (i & 7u));
    at = put_text(out, at, end);
    out[at] = 0;
    return at;
}

extern "C" int tape_sounds_part_shown(void) OP1F_NAMED("tape_sounds_part_shown");
extern "C" int tape_sounds_part_shown(void) {
    return files_on() && ts.ids_known;
}

// For tape_files.cpp, on the disk mode's thread, while no frame of ours works: as it says there.
extern "C" int tape_sounds_part_path(int place, unsigned slot, const char* end, int kept, char* path) OP1F_NAMED("tape_sounds_part_path");
extern "C" int tape_sounds_part_path(int place, unsigned slot, const char* end, int kept, char* path) {
    if (place < 0 || place >= (int)PLACES || slot >= (unsigned)SLOTS) return -1;
    u32 id = ts.ids[place];
    if (id && kept) {
        sound_name(path, ROOT, ts.copy_to == id ? ts.copy_from : id, slot, end);
        if (LOOK_FILE_SIZE(path) > 0) return 1;
        if (end[1] == 'r' && (((ts.raws & (1u << slot)) && ts.raw_who[slot] == id) || (ts.holder[slot] == id && !ts.known))) {   // the slot's own file
            unit_raw(path, slot);
            if (LOOK_FILE_SIZE(path) > 0) return 1;
        }
    }
    brought_sound(path, (u32)place, slot, end);
    return 0;
}

// A place a frame: its tape's id. After the disk mode a tape that was not at its place before is marked in<P>/new.
static void ids_frame() {
    Op1fTapePlace at;
    char text[TEXT_ROOM];
    u32 p = ts.ids_at;
    if (p >= (u32)PLACES) return;
    at.places = at.there = at.loaded = 0;
    int got = op1f_tape_place(&op1f_card_tape_recall, p, KEPT, &at, text, (unsigned)TEXT_ROOM - 1u);
    if (got == OP1F_NOT_NOW) return;
    u32 id = 0;
    if (got > 0 && got < (int)TEXT_ROOM) {
        text[got] = 0;
        id = at.there ? read_id(text) : 0u;
    }
    if (at.loaded) ts.place = p + 1u;
    if (ts.ids_held && id && id != ts.ids_was[p]) {
        char path[PATH_ROOM];
        STOCK_MAKE_FOLDERS((brought_path(path, p, ""), path));
        brought_path(path, p, "new");
        int handle = STOCK_OPEN(path, "w+b");
        if (handle >= 0) STOCK_CLOSE(handle);
    }
    ts.ids[p] = id;
    if (++ts.ids_at < (u32)PLACES) return;
    if (!ts.place && ++ts.ids_pass < 3u) ts.ids_at = 0;   // the loaded one not said yet: once more
    ts.ids_known = 1;
    ts.ids_held = 0;
}

// The end of the disk mode: the places are read again, and the tape loaded is looked at for what was brought or removed.
static void files_back() {
    if (!files_on()) return;
    ts.ids_held = ts.ids_known;
    for (u32 p = 0; p < (u32)PLACES; ++p) ts.ids_was[p] = ts.ids[p];
    ts.ids_at = ts.ids_pass = 0;
    ts.place = 0;
    ts.own_tape = 0;
    ts.bring = 1;
    ts.bring_at = 0;
    ts.bring_made = 0;
}

// The sounds brought for the tape loaded, a slot a frame: 1 when none is left. A sound must be a whole document with a
// type; a recording alone goes with the sound kept. Those of a tape removed before it was loaded are thrown away.
static int raw_give(u32 i);
static int bring_frame() {
    if (!ts.place) {                                      // ids_frame says it
        if (ts.ids_pass >= 3u) ts.bring = 0;
        return ts.bring ? 0 : 1;
    }
    u32 place = ts.place - 1u, i = ts.bring_at;
    char json[PATH_ROOM], raw[PATH_ROOM], to[PATH_ROOM];
    if (i >= (u32)SLOTS) {
        brought_path(json, place, "new");
        if (LOOK_FILE_SIZE(json) >= 0) STOCK_REMOVE(json);
        ts.bring = 0;
        if (ts.brought && may_say()) op1f_log(3, LOG_FILE, 48, "tape sounds: tape %u: sounds from the computer %x", ts.tape, ts.brought);
        ts.brought = 0;
        return 1;
    }
    ++ts.bring_at;
    brought_sound(json, place, i, ".json");
    brought_sound(raw, place, i, ".raw");
    int bytes = LOOK_FILE_SIZE(json), sound = LOOK_FILE_SIZE(raw);
    if (bytes < 0 && sound < 0) return 0;
    u32 good = 0, with = 0;
    if (bytes > 0 && bytes < (int)LIST_ROOM - 16 && !ts.bring_made) {
        ts.list[0] = '[';
        int descriptor = LOOK_FILE_OPEN(json, LOOK_READ_MODE);
        if (descriptor >= 0) {
            good = LOOK_FILE_READ(ts.list + 1, 1, bytes, descriptor) == bytes;
            LOOK_FILE_CLOSE(descriptor);
        }
        ts.list[bytes + 1] = ']';
        good = good && one_sound((u32)bytes + 2u);
        with = good && recorded(ts.list + 1, (u32)bytes, i >> 3) ? 1u : 0u;
    } else if (bytes < 0 && !ts.bring_made) {             // a recording alone
        sound_name(to, ROOT, ts.tape, i, ".json");
        good = with = LOOK_FILE_SIZE(to) > 0 ? 1u : 0u;
    }
    if (good && (ts.raws & (1u << i)) && ts.raw_who[i] == ts.tape && !raw_give(i)) good = 0;
    if (good) {
        char folder[PATH_ROOM];
        u32 at = put_text(folder, 0, ROOT);
        folder[at++] = 't';
        at = put_number(folder, at, ts.tape);
        folder[at++] = '/';
        folder[at] = 0;
        STOCK_MAKE_FOLDERS(folder);
        sound_name(to, ROOT, ts.tape, i, ".raw");
        if (with && sound > 0 && sound <= (int)(i >= 8u ? RAW_DRUM : RAW_SYNTH)) STOCK_RENAME(raw, to);
        else if (bytes >= 0 && !with && LOOK_FILE_SIZE(to) >= 0) STOCK_REMOVE(to);
        if (bytes >= 0) {
            sound_name(to, ROOT, ts.tape, i, ".json");
            STOCK_RENAME(json, to);
        }
        ts.holder[i] = 0;                                 // loaded when he goes there
        ts.user &= ~(1u << i);
        ts.brought |= 1u << i;
    }
    if (LOOK_FILE_SIZE(json) >= 0) STOCK_REMOVE(json);
    if (LOOK_FILE_SIZE(raw) >= 0) STOCK_REMOVE(raw);
    return 0;
}

// ---------------------------------------------------------------- the look at the slots, and what is kept

// 1 when the unit's slots file of a kind is not what it was at the last look (then taken as looked at).
static int slots_moved(u32 kind) {
    const char* path = kind ? "user/drum_slots.json" : "user/synth_slots.json";
    int size = LOOK_FILE_SIZE(path);
    if (size <= 0 || size > (int)LIST_ROOM) return 0;
    int descriptor = LOOK_FILE_OPEN(path, LOOK_READ_MODE);
    if (descriptor < 0) return 0;
    int got = LOOK_FILE_READ(ts.list, 1, size, descriptor);
    LOOK_FILE_CLOSE(descriptor);
    if (got != size) return 0;
    u32 h = hash_of(ts.list, (u32)size);
    if (h == ts.file_hash[kind]) return 0;
    ts.file_hash[kind] = h;
    return 1;
}

static void scan_begin(u32 kinds) {
    ts.scan_kinds = kinds;
    ts.scan_kind = (kinds & 1u) ? 0u : 1u;
    ts.scan = SCAN_SET;
}

static void scan_next() {
    ts.scan = SCAN_NONE;
    if (ts.scan_kind == 0u && (ts.scan_kinds & 2u)) {
        ts.scan_kind = 1;
        ts.scan = SCAN_SET;
    }
}

static void slot_kept(u32 i, u32 id, u32 h) {
    ts.holder[i] = id;
    ts.hash[i] = h;
    if (ts.own_tape == id) ts.own |= 1u << i;
    ts.user &= ~(1u << i);
    ++ts.kept;
    if (may_say()) op1f_log(3, LOG_FILE, 43, "tape sounds: %s %u kept with tape %u", i >= 8u ? "drum" : "synth", (i & 7u) + 1u, id);
}

// A recording is in one place: while its tape's sound is on the slot, the slot's own file is it. It goes to the tape's
// folder by rename when another tape's sound is loaded there (load_look), or as a copy when the tape is left and the slot
// plays on (raws_frame). Taken note of here: a slot's kept sampler or kit whose recording is not in the tape's folder.
static void raw_missing(u32 i) {
    char path[PATH_ROOM];
    sound_name(path, ROOT, ts.holder[i], i, ".raw");
    if (LOOK_FILE_SIZE(path) >= 0) return;
    unit_raw(path, i);
    if (LOOK_FILE_SIZE(path) <= 0) return;
    ts.raws |= 1u << i;
    ts.raw_who[i] = ts.holder[i];
}

static void scan_frame() {
    u32 kind = ts.scan_kind;
    const char* set = kind ? "now/drum_slots" : "now/synth_slots";
    if (ts.scan == (u32)SCAN_SET) {
        if (ts.filed) return;
        int answer = op1f_sound_set_save(&op1f_card_tape_recall, (unsigned)FOLDER, set, kind ? (unsigned)OP1F_KEEP_DRUM : (unsigned)OP1F_KEEP_SYNTH);
        if (!answer) return;
        ts.filed = 1;
        if (answer < 0) {
            fault("not taken", set, answer);
            ts.file_hash[kind] = 0;
            scan_next();
            return;
        }
        ts.scan = SCAN_READ;
        return;
    }
    if (ts.scan == (u32)SCAN_READ) {
        int got = op1f_read(&op1f_card_tape_recall, (unsigned)FOLDER, kind ? "now/drum_slots.json" : "now/synth_slots.json", ts.list, (unsigned)LIST_ROOM);
        if (got == OP1F_NOT_NOW) return;
        if (got <= 0 || !set_split((u32)got)) {
            fault("is no set", set, got);
            ts.file_hash[kind] = 0;
            scan_next();
            return;
        }
        ts.scan_at = 0;
        ts.scan = SCAN_KEEP;
        return;
    }
    for (; ts.scan_at < 8u; ++ts.scan_at) {
        u32 i = kind * 8u + ts.scan_at, b = 1u << i;
        const char* text = ts.list + ts.at[ts.scan_at];
        u32 n = ts.length[ts.scan_at];
        if (ts.asked & b) continue;                       // a load of ours on its way there
        u32 h = hash_of(text, n), keep = ts.who && ts.own_tape == ts.who ? to_keep() & b : 0u;
        if (ts.adopt & b) {
            ts.adopt &= ~b;
            ts.hash[i] = h;
            if (ts.holder[i] && recorded(text, n, kind)) raw_missing(i);
            if (!keep) continue;
        }
        if (h == ts.hash[i] && ts.holder[i] && !(ts.raws & b) && recorded(text, n, kind)) raw_missing(i);   // since the start
        if (!ts.who || (h == ts.hash[i] && !(ts.user & b) && !keep)) continue;
        if ((ts.raws & b) && ts.raw_who[i] != ts.who) {
            ts.file_hash[kind] = 0;                       // the tape left keeps its own first: looked at again
            ts.moved = 1;
            continue;
        }
        if (ts.own_tape == ts.who && (ts.own & b) && ts.holder[i] != ts.who && !(ts.user & b)) {
            ts.hash[i] = h;                               // another tape's sound turned while the tape's own waits: not kept,
            ts.holder[i] = 0;                             // and no tape's any more
            continue;
        }
        if (!may_file()) return;
        char name[NAME_ROOM];
        sound_name(name, "", ts.who, i, ".json");
        int answer = op1f_write(&op1f_card_tape_recall, (unsigned)FOLDER, name, text, n);
        if (answer != (int)n) {
            fault("not written", name, answer);
            ts.file_hash[kind] = 0;                       // looked at again
            scan_next();
            return;
        }
        ++ts.scan_at;
        char path[PATH_ROOM];                             // the recording is the slot's own file from now on, an older one goes
        sound_name(path, ROOT, ts.who, i, ".raw");
        if (LOOK_FILE_SIZE(path) >= 0) STOCK_REMOVE(path);
        ts.raws &= ~b;
        slot_kept(i, ts.who, h);
        if (recorded(text, n, kind)) raw_missing(i);
        return;
    }
    scan_next();
}

// The recordings to copy now: those of a tape left, but for the slots about to be loaded; all of them while PER TAPE is off.
static u32 raws_due() {
    u32 slots = 0;
    if (!ts.raws || !ts.tape || ts.load_waits) return 0;
    for (u32 i = 0; i < (u32)SLOTS; ++i)
        if (ts.raw_who[i] != ts.tape || ts.setting == 1u) slots |= 1u << i;
    return slots & ts.raws & ~ts.bulk & ~ts.asked;
}

// The recordings of another tape on slots the tape `who` is still to keep.
static u32 raws_before() {
    u32 slots = 0, all = choice((u32)OPTION_SAVE, (u32)SAVE_ALL) >= (u32)SAVE_ALL ? (u32)ALL_SLOTS : ts.played;
    for (u32 i = 0; i < (u32)SLOTS; ++i)
        if (ts.raw_who[i] != ts.who) slots |= 1u << i;
    return slots & ts.raws & all & ~ts.own;
}

static void raws_frame(u32 due) {
    if (!ts.raw_at) {
        if (!worker_idle()) return;
        u32 i = 0;
        while (!(due & (1u << i))) ++i;
        unit_raw(ts.io.source, i);
        sound_name(ts.io.target, ROOT, ts.raw_who[i], i, ".raw");
        int size = LOOK_FILE_SIZE(ts.io.source);
        if (size <= 0) {                                  // no recording on the unit any more
            ts.raws &= ~(1u << i);
            return;
        }
        ts.raw_at = i + 1u;
        io_begin((u32)size);
        return;
    }
    int done = io_frame();
    if (!done) return;
    if (done > 0) {
        ts.raws &= ~(1u << (ts.raw_at - 1u));
        ts.copied |= 1u << (ts.raw_at - 1u);
    }
    else fault("not copied", ts.io.target, done);
    ts.raw_at = 0;
}

// A slot's recording given to the folder of its tape by rename, before another sound goes there: 1 when made.
static int raw_give(u32 i) {
    char from[PATH_ROOM], to[PATH_ROOM];
    unit_raw(from, i);
    sound_name(to, ROOT, ts.raw_who[i], i, ".raw");
    if (!STOCK_RENAME(from, to)) return 0;
    ts.raws &= ~(1u << i);
    ts.holder[i] = 0;                                     // the slot plays on from memory; its tape loads it again
    return 1;
}

// ---------------------------------------------------------------- the load, when he goes to a slot

// He goes to a slot when the synth, the drum or the sequencer comes up, and when another slot is in use there.
static void want_look(const Op1fFrame* now) {
    u32 playing = now->mode <= 1u || now->mode == 7u ? 1u : 0u, slot = slot_in_use();
    if (playing && (!ts.last_playing || now->mode != ts.last_mode || slot != ts.last_slot)) ts.want = 1;
    if (!playing) ts.want = 0;
    ts.last_playing = playing;
    ts.last_mode = now->mode;
    ts.last_slot = slot;
}

// t<src>/load.json: a set with the sound alone, at its slot's place.
static void load_set(u32 i) {
    if (ts.scan >= (u32)SCAN_READ || !may_file()) return;   // ts.list holds a set being kept
    char name[NAME_ROOM];
    sound_name(name, "", ts.src, i, ".json");
    u32 at = 0;
    ts.list[at++] = '[';
    for (u32 k = 0; k < (i & 7u); ++k) at = put_text(ts.list, at, "null,");
    int got = op1f_read(&op1f_card_tape_recall, (unsigned)FOLDER, name, ts.list + at, (unsigned)LIST_ROOM - 64u);
    if (got <= 0) {
        if (got == OP1F_NOT_NOW) return;
        if (i == slot_in_use()) ts.want = 0;
        ts.own &= ~(1u << i);
        if (may_say()) op1f_log(2, LOG_FILE, 45, "tape sounds: %s not read (answer %d)", name, got);
        return;
    }
    at += (u32)got;
    ts.list[at++] = ']';
    sub_name(name, ts.src);
    u32 end = 0;
    while (name[end]) ++end;
    name[put_text(name, end, "/load.json")] = 0;
    int answer = op1f_write(&op1f_card_tape_recall, (unsigned)FOLDER, name, ts.list, at);
    if (answer == (int)at) ts.load_set = i + 1u;
    else fault("not written", name, answer);
}

static u32 load_free(u32 i) {
    return !(ts.raws & (1u << i)) || (ts.raw_at != i + 1u && worker_idle());   // its recording can be given
}

// The next slot to load without his going there: the one in use, the other instrument's, then the rest: + 1, 0 none now.
static u32 bulk_next() {
    if (ts.src != ts.tape && ts.copy_to) return 0;        // a copied tape's files first
    u32 use = slot_in_use(), shown = use & 8u, other = shown ? RD32(SHOWN_SYNTH) & 7u : 8u + (RD32(SHOWN_DRUM) & 7u);
    if ((ts.bulk & (1u << use)) && load_free(use)) return use + 1u;
    if ((ts.bulk & (1u << other)) && load_free(other)) return other + 1u;
    for (u32 k = 0; k < (u32)SLOTS; ++k) {
        u32 i = k ^ shown;
        if ((ts.bulk & (1u << i)) && load_free(i)) return i + 1u;
    }
    return 0;
}

static void load_look() {
    if (!ts.tape || ts.load_waits || ts.own_tape != ts.tape || ts.asked || !ts.known || (ts.who && ts.who != ts.tape)) return;
    u32 next = 0;
    if (ts.want && !(ts.last_mode <= 1u && (RD32(INSTRUMENT) ? 1u : 0u) != ts.last_mode)) {   // the instrument follows its key a frame later
        u32 i = slot_in_use();
        if (!(pending() & (1u << i))) ts.want = 0;
        else if (load_free(i)) next = i + 1u;
    }
    ts.bulk &= pending();
    if (!next) next = bulk_next();
    if (!next) return;
    u32 i = next - 1u, b = 1u << i;
    char name[NAME_ROOM];
    sound_name(name, "", ts.src, i, "");
    // A recording: the base renames it onto the slot, which takes no time. It does so for a set alone: the sound is written
    // as one, load.json. Not out of an original's folder. The slot is no tape's in the journal before that: at a start
    // that finds it so, the recording gone from the folder and one on the slot, a cut came behind the rename, and the base
    // takes the slot's own.
    char path[PATH_ROOM], own[PATH_ROOM];
    sound_name(path, ROOT, ts.src, i, ".raw");
    unit_raw(own, i);
    u32 take = ts.src == ts.tape && (LOOK_FILE_SIZE(path) > 0 || (!ts.holder[i] && !(ts.raws & b) && LOOK_FILE_SIZE(own) > 0)) ? 1u : 0u;
    if (take && ts.load_set != i + 1u) {
        load_set(i);
        if (ts.load_set == i + 1u && !(ts.raws & b)) ts.holder[i] = 0;
        return;
    }
    if (take && (ts.raws & b)) {
        (void)raw_give(i);                                // the other tape's first; its slot no tape's from here on
        return;
    }
    if (take && state_open()) return;
    ts.load_set = 0;
    if ((ts.raws & b) && !raw_give(i)) return;            // again at the next frame
    if (take) {
        sub_name(name, ts.src);
        u32 at = 0;
        while (name[at]) ++at;
        name[put_text(name, at, "/load")] = 0;
    }
    ts.loaded = 0;
    ts.load_take = take;
    ts.asked = b;
    int answer = take ? op1f_sound_set_load(&op1f_card_tape_recall, (unsigned)FOLDER, name, kind_of(i), i & 7u, (unsigned)OP1F_SOUND_TAKE_FILE)
                      : op1f_sound_load(&op1f_card_tape_recall, (unsigned)FOLDER, name, kind_of(i), i & 7u);
    if (answer > 0) {
        if (i == slot_in_use()) ts.want = 0;
        ts.load_slot = i;
        ts.load_at = ts.live;
        return;
    }
    ts.asked = 0;
    if (!answer) {                                        // not now: again at the next frame
        ts.load_set = take ? i + 1u : 0u;
        return;
    }
    if (i == slot_in_use()) ts.want = 0;
    ts.own &= ~b;
    if (may_say()) op1f_log(2, LOG_FILE, 45, "tape sounds: %s not loaded (answer %d)", name, answer);
}

static void load_end() {
    u32 i = ts.load_slot, b = 1u << i;
    u32 told = (ts.loaded & b) ? 1u : 0u;
    if (!told && ts.live - ts.load_at < (u32)LOAD_MS) return;
    if (told && op1f_sound_busy((int)kind_of(i), (int)(i & 7u)) > 0) return;
    char path[PATH_ROOM];
    u32 at = put_text(path, 0, ROOT);
    path[at++] = 't';
    at = put_number(path, at, ts.src);
    path[put_text(path, at, "/load.json")] = 0;
    if (LOOK_FILE_SIZE(path) >= 0) STOCK_REMOVE(path);
    ts.asked = 0;
    ts.bulk &= ~b;
    if (!told) {
        if (may_say()) op1f_log(2, LOG_FILE, 46, "tape sounds: %s %u of tape %u not told loaded in 20 s", i >= 8u ? "drum" : "synth", (i & 7u) + 1u, ts.own_tape);
        return;
    }
    ts.holder[i] = ts.own_tape;
    if (ts.load_take && !(ts.raws & b)) raw_missing(i);   // the slot's own file is its recording now
    ts.adopt |= b;                                        // its hash is taken at once
    ts.user &= ~b;
    ++ts.loads;
    if (may_say()) op1f_log(3, LOG_FILE, 44, "tape sounds: %s %u of tape %u loaded, %u ms", i >= 8u ? "drum" : "synth", (i & 7u) + 1u, ts.own_tape, ts.live - ts.load_at);
}

// ---------------------------------------------------------------- the tidy (tape recall 7, base 79)

// Once a start, while nothing else is to do (tidy_ready), the sets of ids no tape on the unit holds and the journal
// does not name are removed: a deleted tape's set (its entry gone from the tape list; its file, which still holds its
// id, is never read). Phase 1 reads the eight places of the unit's tape list, one a frame (OP1F_NOT_NOW: again at the
// next frame; any other error, or a list of other than eight places, stops the tidy for this start; a place holds a
// tape when the base says `there`, by its label in the unit's index): the ids in use are every place's that holds a tape, and
// the journal's own (journal_ids); the place loaded must read the pack's own tape; an id read from `next` on raises
// `next` (and the guard) as tape_loaded() does. Phase 2 lists the sub folders t<N> and the files t<N>.set and version
// 1's t<N>-sK/t<N>-dK (.json, .raw), N as put_number writes it: a set to remove is an id below `next` not in use, at
// most 64 a start; any other name is left alone. Then, when there is a set to remove, the look (tape recall 8, below): a
// set whose id a file on the unit names is kept. Phase 3, a set at a time, each call through may_file(): the marker,
// then each file op1f_list_in lists in t<N>/, then version 1's files, then the folder (one holding entries afterwards
// is listed and emptied once more, then left). A step begun, a tape load told or the disk mode sends the tidy back to
// phase 1 (tidy_back), and so does an id of the journal phase 1 did not take; nothing of the journal changes but
// `next` and the guard, so that a cut leaves the next start to do it again.

static int tidy_base() {
    return &op1f_tapes_1 != 0 && &op1f_sub_folders_1 != 0;
}

static void tidy_stop() {
    ts.tidy = TIDY_DONE;
}

static int tidy_used(u32 id) {
    for (u32 k = 0; k < ts.used_n; ++k)
        if (ts.used[k] == id) return 1;
    return 0;
}

// 1 when id is among the ids in use (0 when there is no room: the tidy then stops).
static int tidy_use(u32 id) {
    if (!id || tidy_used(id)) return 1;
    if (ts.used_n >= (u32)USED_ROOM) return 0;
    ts.used[ts.used_n++] = id;
    return 1;
}

// The journal's own ids: the tape loaded, the last read, one just given and what its tape read before, a copy and its
// original, a value waiting to be set, the tape changes are kept for.
static u32 journal_ids(u32* ids) {
    u32 n = 0;
    ids[n++] = ts.tape;
    ids[n++] = ts.seen;
    ids[n++] = ts.fresh;
    ids[n++] = ts.fresh_was;
    ids[n++] = ts.copy_to;
    ids[n++] = ts.copy_from;
    ids[n++] = ts.set_waits ? ts.set_id : 0u;
    ids[n++] = ts.who;
    return n;
}

// 1 when nothing else is to do: the tape loaded known, nothing to keep, load or copy, 10 s after the start.
static int tidy_ready() {
    return !ts.aside && ts.first_read && !ts.load_waits && !ts.set_waits && ts.tape && !ts.copy_to && !ts.scan && !raws_due() && !ts.want && !ts.bulk && !ts.asked && !ts.io.on &&
           ts.live >= (u32)TIDY_MS;
}

// 1 when what phase 1 read no longer holds: another tape loaded, or an id of the journal it did not take.
static int tidy_moved() {
    if (ts.tape != ts.tidy_tape) return 1;
    u32 ids[JOURNAL_IDS];
    u32 n = journal_ids(ids);
    for (u32 k = 0; k < n; ++k)
        if (ids[k] && !tidy_used(ids[k])) return 1;
    return 0;
}

static u32 look_length(const char* text) {
    u32 n = 0;
    while (text[n]) ++n;
    return n;
}

// The id N of a name that begins t<N>, N as put_number writes it (no leading zero, 1 to ID_MOST), what follows into
// *rest; 0 for any other name.
static u32 name_id(const char* p, const char** rest) {
    if (p[0] != 't' || p[1] < '1' || p[1] > '9') return 0;
    u32 v = 0;
    const char* q = take_number(p + 1, &v);
    if (!q || v > (u32)ID_MOST) return 0;
    *rest = q;
    return v;
}

// Version 1's file of what follows t<N>: -sK or -dK (K 0 to 7) and .json or .raw: its bit (2 slot + 1 for .raw), or -1.
static int v1_bit(const char* rest) {
    if (rest[0] != '-' || (rest[1] != 's' && rest[1] != 'd') || rest[2] < '0' || rest[2] > '7') return -1;
    int slot = (rest[1] == 'd' ? 8 : 0) + (rest[2] - '0');
    if (same_text(rest + 3, ".json")) return slot * 2;
    if (same_text(rest + 3, ".raw")) return slot * 2 + 1;
    return -1;
}

// A set to remove: an id below next that is not in use (one at or above next is left alone and counted).
static void tidy_candidate(u32 id, u32 has, u32 v1) {
    if (tidy_used(id)) return;
    if (id >= ts.next) {
        ++ts.tidy_left;
        return;
    }
    for (u32 k = 0; k < ts.tidy_n; ++k) {
        if (ts.tidy_ids[k] != id) continue;
        ts.tidy_has[k] |= has;
        ts.tidy_v1[k] |= v1;
        return;
    }
    if (ts.tidy_n >= (u32)TIDY_MOST) {
        ++ts.tidy_over;
        return;
    }
    ts.tidy_ids[ts.tidy_n] = id;
    ts.tidy_has[ts.tidy_n] = has;
    ts.tidy_v1[ts.tidy_n] = v1;
    ++ts.tidy_n;
}

static void tidy_begin() {
    ts.tidy = TIDY_READ;
    ts.tidy_place = ts.tidy_there = ts.tidy_loaded = ts.tidy_most = ts.tidy_tape = 0;
    ts.used_n = ts.tidy_n = ts.tidy_over = ts.tidy_left = 0;
    ts.tidy_at = ts.tidy_part = ts.tidy_round = ts.tidy_names = ts.tidy_name_at = 0;
    ts.tidy_removed = ts.tidy_failed = ts.tidy_mark = 0;
    ts.look_files = ts.look_kept = 0;
}

// Phase 1: one place a frame.
static void tidy_read() {
    Op1fTapePlace at;
    char text[TEXT_ROOM];
    u32 p = ts.tidy_place;
    at.places = at.there = at.loaded = 0;
    at.label[0] = 0;
    int got = op1f_tape_place(&op1f_card_tape_recall, p, KEPT, &at, text, (unsigned)TEXT_ROOM - 1u);
    if (got == OP1F_NOT_NOW) return;
    if (got < 0 || got > (int)TEXT_ROOM - 1) {
        tidy_stop();
        if (may_say()) op1f_log(2, LOG_FILE, 70, "tape sounds: tidy: tape place %u not read (answer %d): no set removed at this start", p, got);
        return;
    }
    if (at.places != (u32)PLACES) {                       // not the tape list the unit keeps: nothing is decided from it
        tidy_stop();
        if (may_say()) op1f_log(2, LOG_FILE, 80, "tape sounds: tidy: the tape list answers %u places, not %u: no set removed at this start", at.places, (u32)PLACES);
        return;
    }
    if (at.there) {
        u32 id = 0;
        ++ts.tidy_there;
        if (got > 0) {
            text[got] = 0;
            id = read_id(text);
            if (!id) {                                    // not a value of ours: what it names is not known
                tidy_stop();
                if (may_say()) op1f_log(2, LOG_FILE, 71, "tape sounds: tidy: tape place %u holds a value tape recall does not write (%d bytes): no set removed at this start", p, got);
                return;
            }
        }
        if (at.loaded) {
            ++ts.tidy_loaded;
            if (id != ts.tape) {
                tidy_stop();
                if (may_say()) op1f_log(2, LOG_FILE, 72, "tape sounds: tidy: the tape loaded (place %u) reads id %u, not %u: no set removed at this start", p, id, ts.tape);
                return;
            }
        }
        if (id) {
            if (!tidy_use(id)) {
                tidy_stop();
                return;
            }
            if (id > ts.tidy_most) ts.tidy_most = id;
        }
    }
    if (++ts.tidy_place < (u32)PLACES) return;
    if (!ts.tidy_there || !ts.tidy_loaded) {
        tidy_stop();
        if (may_say()) op1f_log(2, LOG_FILE, 73, "tape sounds: tidy: %u places hold a tape, %u of them loaded: no set removed at this start", ts.tidy_there, ts.tidy_loaded);
        return;
    }
    u32 ids[JOURNAL_IDS];
    u32 n = journal_ids(ids);
    for (u32 k = 0; k < n; ++k)
        if (!tidy_use(ids[k])) {
            tidy_stop();
            return;
        }
    if (ts.tidy_most >= ts.next) {                        // as tape_loaded(): never given again
        ts.next = ts.tidy_most + 1u;
        if (may_say()) op1f_log(3, LOG_FILE, 74, "tape sounds: tidy: a tape on the unit holds id %u: next id %u", ts.tidy_most, ts.next);
    }
    ts.tidy_tape = ts.tape;
    ts.tidy = TIDY_FOLDERS;
}

// The look (tape recall 8), between phases 2 and 3 and only when there is a set to remove. A tape finds its sounds by one
// thing, the id in its document (the member tape_sounds). The unit's eight places are read in phase 1, but a pack may
// hold more tapes, each one's document in a file of the pack's own, and nothing tells tape recall of them; a copy of a
// tape made that way even has its original's id. So the files where a pack may keep a tape's document are read, and a
// set whose id one of them names is kept. It is the files that count, not the pack that wrote them: a set is kept also
// while that pack is off the unit or left out of a start.
//
// What is read: the files right in user/ (but tape01.json to tape08.json, the eight places' own: phase 1 read those that
// hold a tape, and a deleted tape's is left behind with its id), and every file under user/pf/, where packs keep theirs
// (but this pack's own folder), however deep. First those named .json, whatever their size, then the others up to 1 MB
// but the recordings (sound_file: a folder of samples would hold the look up for minutes).
// The text is looked through as it lies, not as JSON: the word tape_sounds, a colon, and a value in braces, also where
// the document is a text inside another (its quotes behind a backslash). The look ends early once every set to remove
// has been found to be in use. In doubt nothing is removed at this start (look_stop, a line): a folder not listed or with
// more names than fit, a file not read, gone since its folder was listed or of another size than at its first piece, a
// .json file with nothing in it (caught while it is written), a value of that name that is not one of ours.
//
// A frame lists one folder, or reads one piece of a file (8 KB), or passes over a few names. A tape load told, a step or
// the disk mode sends the tidy back to phase 1, as in every phase: a pack that moves a tape's document does it around a
// tape load.

static const char LOOK_USER[] = "user";
static const char LOOK_PACKS[] = "user/pf";
static const char LOOK_OWN[] = "user/pf/tape sounds";     // the card's folder: user/pf/ and its place

static void look_stop(const char* why) {
    tidy_stop();
    if (may_say()) op1f_log(2, LOG_FILE, 81, "tape sounds: tidy: %.120s: %s: no set removed at this start", ts.look_path, why);
}

static void look_begin() {
    char* folders = ts.list + LOOK_NAMES;
    ts.look_pass = ts.look_folder = ts.look_names = ts.look_size = 0;
    u32 at = put_text(folders, 0, LOOK_USER);
    folders[at++] = 0;
    at = put_text(folders, at, LOOK_PACKS);
    folders[at++] = 0;
    ts.look_folders = at;
    ts.tidy = TIDY_LOOK;
}

// 1 when `text`, of `length` characters, ends with `end`.
static int ends_with(const char* text, u32 length, const char* end) {
    u32 n = 0;
    while (end[n]) ++n;
    return length >= n && same_text(text + length - n, end);
}

// 1 for the document of one of the unit's eight places, tape01.json to tape08.json.
static int place_file(const char* name) {
    return same(name, 5, "tape0") && name[5] >= '1' && name[5] <= '8' && same_text(name + 6, ".json");
}

// 1 for a recording by its name, in small letters or capitals: never a tape's document.
static int sound_file(const char* name, u32 length) {
    static const char ENDS[][6] = { ".wav", ".aif", ".aiff", ".raw", ".sf2" };
    for (u32 k = 0; k < sizeof ENDS / sizeof ENDS[0]; ++k) {
        u32 n = 0, i = 0;
        while (ENDS[k][n]) ++n;
        if (length < n) continue;
        while (i < n && (name[length - n + i] | 0x20) == (ENDS[k][i] | 0x20)) ++i;
        if (i == n) return 1;
    }
    return 0;
}

// A file names tape `id`: its set, if among those to remove, is kept.
static void look_found(u32 id) {
    for (u32 k = 0; k < ts.tidy_n; ++k) {
        if (ts.tidy_ids[k] != id) continue;
        --ts.tidy_n;
        ts.tidy_ids[k] = ts.tidy_ids[ts.tidy_n];
        ts.tidy_has[k] = ts.tidy_has[ts.tidy_n];
        ts.tidy_v1[k] = ts.tidy_v1[ts.tidy_n];
        ++ts.look_kept;
        return;
    }
}

// 1 for a character that is only the writing of a text inside another: a backslash, or the letter behind one that
// stands for a line's end or a tab.
static int written_so(const char* b, u32 p) {
    return b[p] == '\\' || (p && b[p - 1] == '\\' && (b[p] == 'n' || b[p] == 'r' || b[p] == 't'));
}

// The ids n bytes of a file name (`last`: its end; otherwise a word in the last LOOK_OVER bytes is the next piece's):
// 0 when one of them is not a value of ours.
static int look_piece(const char* b, u32 n, u32 last) {
    for (u32 i = 0; i + sizeof KEPT - 1u <= n; ++i) {
        u32 k = 0;
        while (KEPT[k] && b[i + k] == KEPT[k]) ++k;
        if (KEPT[k]) continue;
        if (!last && i >= n - (u32)LOOK_OVER) return 1;
        u32 p = i + k, seen = 0;
        for (; p < n; ++p) {                              // the key's end, then a colon, then the value's brace
            char c = b[p];
            if (written_so(b, p)) continue;
            if (c == ':' && !seen) seen = 1;
            else if (c != ' ' && c != '\t' && c != '\r' && c != '\n' && (c != '"' || seen)) break;
        }
        if (p >= n) return 0;                             // the text ends in it: a document cut short
        if (!seen || b[p] != '{') continue;               // the word alone: not a tape's value
        char text[TEXT_ROOM];
        u32 at = 0;
        for (; p < n && at < (u32)TEXT_ROOM - 1u; ++p) {
            if (written_so(b, p)) continue;
            text[at++] = b[p];
            if (b[p] == '}') break;
        }
        text[at] = 0;
        u32 id = read_id(text);
        if (!id) return 0;
        look_found(id);
    }
    return 1;
}

// The folder at look_folder listed: its names into ts.list.
static void look_list() {
    const char* folder = ts.list + LOOK_NAMES + ts.look_folder;
    ts.look_path[put_text(ts.look_path, 0, folder)] = 0;
    void* dir = LOOK_DIR_OPEN(folder);
    if (!dir) {
        look_stop("not listed");
        return;
    }
    u32 at = 0, names = 0, whole = 1;
    for (;;) {
        const char* entry = LOOK_DIR_NEXT(dir);
        if (!entry) break;
        const char* name = entry + DIR_NAME_AT;
        if (name[0] == '.' && (name[1] == 0 || (name[1] == '.' && name[2] == 0))) continue;
        u32 n = 0;
        while (name[n]) ++n;
        if (sound_file(name, n)) continue;
        if (at + n + 1u > (u32)LOOK_NAMES) {
            whole = 0;
            break;
        }
        for (u32 k = 0; k <= n; ++k) ts.list[at + k] = name[k];
        at += n + 1u;
        ++names;
    }
    LOOK_DIR_CLOSE(dir);
    if (!whole) {
        look_stop("more names than fit");
        return;
    }
    ts.look_names = names;
    ts.look_name_at = 0;
}

// A piece of the file at look_path read and looked through: 1 when the file is done, 0 when not (or the look stopped).
static int look_read() {
    char* piece = ts.list + LOOK_NAMES + LOOK_FOLDERS;
    u32 left = ts.look_size - ts.look_at;
    u32 want = left < (u32)LOOK_PIECE ? left : (u32)LOOK_PIECE;
    int got = -1;
    if (ts.look_at && LOOK_FILE_SIZE(ts.look_path) != (int)ts.look_size) {
        look_stop("changed while it was read");
        return 0;
    }
    int descriptor = LOOK_FILE_OPEN(ts.look_path, LOOK_READ_MODE);
    if (descriptor >= 0) {
        if (!ts.look_at || LOOK_FILE_SEEK(descriptor, ts.look_at, 0, 0) == (int)ts.look_at) got = LOOK_FILE_READ(piece, 1, (int)want, descriptor);
        LOOK_FILE_CLOSE(descriptor);
    }
    if (got != (int)want) {
        look_stop("not read");
        return 0;
    }
    if (!look_piece(piece, want, want == left ? 1u : 0u)) {
        look_stop("a tape's value tape recall does not write");
        return 0;
    }
    if (want == left) {
        ts.look_size = 0;
        ++ts.look_files;
        return 1;
    }
    ts.look_at += want - (u32)LOOK_OVER;
    return 0;
}

static void tidy_look() {
    char* folders = ts.list + LOOK_NAMES;
    for (u32 turn = 0; turn < (u32)LOOK_A_FRAME; ++turn) {
        if (!ts.tidy_n) {                                 // every set to remove is in use
            ts.tidy = TIDY_REMOVE;
            return;
        }
        if (!ts.look_names) {
            if (ts.look_folder < ts.look_folders) {
                look_list();                              // alone in its frame; its names from the next on
                if (ts.tidy == (u32)TIDY_LOOK && !ts.look_names) ts.look_folder += look_length(folders + ts.look_folder) + 1u;
                return;
            }
            if (ts.look_pass) {                           // everything read: no file names what is left
                ts.tidy = TIDY_REMOVE;
                return;
            }
            ts.look_pass = 1;
            ts.look_folder = 0;
            continue;
        }
        const char* folder = folders + ts.look_folder;
        const char* name = ts.list + ts.look_name_at;
        u32 length = look_length(name), done = 1;
        if (!ts.look_size) {
            u32 at = put_text(ts.look_path, 0, folder);
            if (at + length + 2u > (u32)LOOK_PATH) {
                look_stop("a name too long");
                return;
            }
            ts.look_path[at++] = '/';
            at = put_text(ts.look_path, at, name);
            ts.look_path[at] = 0;
            u32 top = same_text(folder, LOOK_USER) ? 1u : 0u;
            if (LOOK_IS_FOLDER(ts.look_path)) {           // looked through later, but user/'s other folders and the pack's own
                if (!ts.look_pass && !top && !same_text(ts.look_path, LOOK_OWN)) {
                    if (ts.look_folders + at + 1u > (u32)LOOK_FOLDERS) {
                        look_stop("more folders than fit");
                        return;
                    }
                    ts.look_folders = put_text(folders, ts.look_folders, ts.look_path);
                    folders[ts.look_folders++] = 0;
                }
            } else {
                u32 json = ends_with(name, length, ".json") ? 1u : 0u;
                if (json != ts.look_pass && !(top && place_file(name))) {
                    int size = LOOK_FILE_SIZE(ts.look_path);
                    if (size < 0) {
                        look_stop("gone since its folder was listed");
                        return;
                    }
                    if (!size && json) {
                        look_stop("nothing in it");
                        return;
                    }
                    if (size && (json || size <= (int)LOOK_LARGE)) {
                        ts.look_size = (u32)size;
                        ts.look_at = 0;
                    }
                }
            }
        }
        u32 read = ts.look_size;
        if (read) done = look_read() ? 1u : 0u;
        if (ts.tidy != (u32)TIDY_LOOK) return;            // stopped
        if (done) {
            ts.look_name_at += length + 1u;
            if (!--ts.look_names) ts.look_folder += look_length(folder) + 1u;
        }
        if (read) return;                                 // one piece a frame
    }
}

// Phase 2: the sub folders t<N>.
static void tidy_folders() {
    int n = op1f_folders(&op1f_card_tape_recall, (unsigned)FOLDER, ts.list, (unsigned)LIST_ROOM);
    if (n == OP1F_NOT_NOW) return;
    if (n < 0) {
        tidy_stop();
        if (may_say()) op1f_log(2, LOG_FILE, 75, "tape sounds: tidy: the sub folders not listed (answer %d): no set removed at this start", n);
        return;
    }
    const char* p = ts.list;
    for (int k = 0; k < n; ++k) {
        const char* rest = 0;
        u32 id = name_id(p, &rest);
        if (same_text(p, NOW_FOLDER) || (p[0] == 'i' && p[1] == 'n')) {}
        else if (id && !*rest) tidy_candidate(id, (u32)HAS_FOLDER, 0);
        else ++ts.tidy_left;
        while (*p) ++p;
        ++p;
    }
    ts.tidy = TIDY_FILES;
}

// Phase 2: the markers t<N>.set and version 1's files.
static void tidy_files() {
    int n = op1f_list(&op1f_card_tape_recall, (unsigned)FOLDER, ts.list, (unsigned)LIST_ROOM);
    if (n == OP1F_NOT_NOW) return;
    if (n < 0) {
        tidy_stop();
        if (may_say()) op1f_log(2, LOG_FILE, 76, "tape sounds: tidy: the folder not listed (answer %d): no set removed at this start", n);
        return;
    }
    const char* p = ts.list;
    for (int k = 0; k < n; ++k) {
        const char* rest = 0;
        u32 id = name_id(p, &rest);
        int bit = id ? v1_bit(rest) : -1;
        if (id && same_text(rest, ".set")) tidy_candidate(id, (u32)HAS_MARK, 0);
        else if (bit >= 0) tidy_candidate(id, 0, 1u << bit);
        else if (!same_text(p, JOURNAL[0]) && !same_text(p, JOURNAL[1]) && !same_text(p, STATE_FILE)) ++ts.tidy_left;
        while (*p) ++p;
        ++p;
    }
    if ((ts.tidy_left || ts.tidy_over) && !ts.said_left) {
        ts.said_left = 1;
        if (may_say())
            op1f_log(3, LOG_FILE, 77, "tape sounds: tidy: %u names left alone (not a set's, or an id from %u on); %u names of sets past the first %u, left for a later start",
                     ts.tidy_left, ts.next, ts.tidy_over, (u32)TIDY_MOST);
    }
    if (ts.tidy_n) look_begin();
    else ts.tidy = TIDY_REMOVE;                           // nothing to remove: the end's line
}

// The set at tidy_at done: its line, then the next.
static void tidy_set_done(const char* folder, int answer) {
    u32 id = ts.tidy_ids[ts.tidy_at];
    if (ts.tidy_removed || ts.tidy_mark || folder[0] == 'r') ++ts.tidy_sets;
    ts.tidy_files += ts.tidy_removed;
    if (may_say())
        op1f_log(ts.tidy_failed || folder[0] == 'l' ? 2 : 3, LOG_FILE, 78, "tape sounds: tidy: tape %u's set (no tape holds it): marker %s, %u files removed, %u not, folder %s (answer %d)", id,
                 ts.tidy_mark ? "removed" : "none", ts.tidy_removed, ts.tidy_failed, folder, answer);
    ++ts.tidy_at;
    ts.tidy_part = PART_MARK;
    ts.tidy_round = 0;
    ts.tidy_names = 0;
    ts.tidy_removed = ts.tidy_failed = ts.tidy_mark = 0;
}

// Phase 3: one call a frame, alone in it.
static void tidy_remove() {
    char name[PATH_ROOM];
    for (;;) {
        if (ts.tidy_at >= ts.tidy_n) {
            tidy_stop();
            if (may_say())
                op1f_log(3, LOG_FILE, 79, "tape sounds: tidy: %u places read, %u ids in use, %u sets removed (%u files), %u kept (a file names their tape; %u files read)", (u32)PLACES,
                         ts.used_n, ts.tidy_sets, ts.tidy_files, ts.look_kept, ts.look_files);
            return;
        }
        u32 c = ts.tidy_at, id = ts.tidy_ids[c];
        if (ts.tidy_part == (u32)PART_MARK) {
            if (!(ts.tidy_has[c] & (u32)HAS_MARK)) {
                ts.tidy_part = PART_LIST;
                continue;
            }
            if (!may_file()) return;
            mark_name(name, id);
            int answer = op1f_remove(&op1f_card_tape_recall, (unsigned)FOLDER, name);
            if (answer == OP1F_NOT_NOW) return;
            if (answer != 0 && answer != OP1F_NO_FILE) {      // the marker stays: its set is left whole
                ts.tidy_has[c] = 0;
                ts.tidy_v1[c] = 0;
                tidy_set_done("left with its marker", answer);
                return;
            }
            ts.tidy_mark = answer == 0 ? 1u : 0u;
            ts.tidy_part = PART_LIST;
            return;
        }
        if (ts.tidy_part == (u32)PART_LIST) {
            if (!(ts.tidy_has[c] & (u32)HAS_FOLDER)) {
                ts.tidy_part = PART_V1;
                continue;
            }
            if (!may_file()) return;
            sub_name(name, id);
            int n = op1f_list_in(&op1f_card_tape_recall, (unsigned)FOLDER, name, ts.list, (unsigned)LIST_ROOM);
            if (n == OP1F_NOT_NOW) return;
            if (n < 0) {                                      // gone (OP1F_NO_FILE), or not listed: the folder left as it is
                if (n != OP1F_NO_FILE) ++ts.tidy_failed;
                ts.tidy_has[c] &= ~(u32)HAS_FOLDER;
                ts.tidy_part = PART_V1;
                return;
            }
            ts.tidy_names = (u32)n;
            ts.tidy_name_at = 0;
            ts.tidy_part = PART_NAMES;
            return;
        }
        if (ts.tidy_part == (u32)PART_NAMES) {
            if (!ts.tidy_names) {
                ts.tidy_part = PART_V1;
                continue;
            }
            const char* f = ts.list + ts.tidy_name_at;
            u32 len = 0;
            while (f[len]) ++len;
            sub_name(name, id);
            u32 at = 0;
            while (name[at]) ++at;
            if (at + 1u + len > (u32)PATH_MOST) {             // past the base's names: left
                ++ts.tidy_failed;
                ts.tidy_name_at += len + 1u;
                --ts.tidy_names;
                continue;
            }
            if (!may_file()) return;
            name[at++] = '/';
            for (u32 k = 0; k <= len; ++k) name[at + k] = f[k];
            int answer = op1f_remove(&op1f_card_tape_recall, (unsigned)FOLDER, name);
            if (answer == OP1F_NOT_NOW) return;
            if (answer == 0) ++ts.tidy_removed;
            else if (answer != OP1F_NO_FILE) ++ts.tidy_failed;
            ts.tidy_name_at += len + 1u;
            --ts.tidy_names;
            return;
        }
        if (ts.tidy_part == (u32)PART_V1) {
            u32 v = ts.tidy_v1[c];
            if (!v) {
                ts.tidy_part = PART_FOLDER;
                continue;
            }
            u32 k = 0;
            while (!(v & (1u << k))) ++k;
            if (!may_file()) return;
            v1_name(name, id, k >> 1, (k & 1u) ? ".raw" : ".json");
            int answer = op1f_remove(&op1f_card_tape_recall, (unsigned)FOLDER, name);
            if (answer == OP1F_NOT_NOW) return;
            if (answer == 0) ++ts.tidy_removed;
            else if (answer != OP1F_NO_FILE) ++ts.tidy_failed;
            ts.tidy_v1[c] &= ~(1u << k);
            return;
        }
        if (!(ts.tidy_has[c] & (u32)HAS_FOLDER)) {             // PART_FOLDER
            tidy_set_done("none", 0);
            continue;
        }
        if (!may_file()) return;
        sub_name(name, id);
        int answer = op1f_remove_folder(&op1f_card_tape_recall, (unsigned)FOLDER, name);
        if (answer == OP1F_NOT_NOW) return;
        if (answer > 0 && !ts.tidy_round) {                   // entries in it still: listed and emptied once more
            ts.tidy_round = 1;
            ts.tidy_part = PART_LIST;
            return;
        }
        tidy_set_done(answer == 0 || answer == OP1F_NO_FILE ? "removed" : "left", answer);
        return;
    }
}

// The tidy's frame, from idle() when it has nothing else to do.
static void tidy_frame() {
    if (ts.tidy == (u32)TIDY_DONE || !tidy_base()) return;
    if (!tidy_ready()) {
        tidy_back();
        return;
    }
    if (ts.tidy == (u32)TIDY_WAIT) tidy_begin();
    if (ts.tidy == (u32)TIDY_READ) {
        tidy_read();
        return;
    }
    if (tidy_moved()) {
        tidy_back();
        return;
    }
    if (ts.tidy == (u32)TIDY_FOLDERS) tidy_folders();
    else if (ts.tidy == (u32)TIDY_FILES) tidy_files();
    else if (ts.tidy == (u32)TIDY_LOOK) tidy_look();
    else tidy_remove();
}

// ---------------------------------------------------------------- the work, one thing a frame

static u32 kinds_of(u32 slots) {
    return ((slots & 0xffu) ? 1u : 0u) | ((slots & 0xff00u) ? 2u : 0u);
}

static void work() {
    u32 next = RD32(WORKER_NEXT), end = RD32(WORKER_FREE), ring = next | end << 8;
    if (ring != ts.ring || next != end || RD32(WORKER_JOB)) {
        ts.ring = ring;
        ts.quiet_at = ts.live + (u32)QUIET_MS;
        ts.moved = 1;
    }
    u32 on = per_tape_on() ? 1u : 0u;
    if (ts.setting != on + 1u) {
        if (ts.setting || !on) {                          // turned; or off from the start
            ts.who = 0;
            if (on) {
                for (u32 i = 0; i < (u32)SLOTS; ++i) ts.holder[i] = 0;   // what plays is no tape's: the tape's own wait
                ts.adopt = (u32)ALL_SLOTS;
                ts.user = 0;
                if (choice((u32)OPTION_SAVE, (u32)SAVE_ALL) >= (u32)SAVE_ALL) {   // every sound kept: what plays is the tape's
                    ts.adopt = 0;
                    ts.user = (u32)ALL_SLOTS;
                }
            }
            ts.bulk = ts.note = 0;
            if (ts.setting && may_say()) op1f_log(3, LOG_FILE, 50, "tape sounds: PER TAPE turned %s", on ? "on" : "off");
        }
        ts.setting = on + 1u;
    }
    notes_take(on);
    if (ts.asked) load_end();
    else if ((ts.want || ts.bulk) && on) load_look();
    if (ts.again_at) {
        if (ts.live < ts.again_at) return;
        ts.again_at = 0;
        ts.moved = 1;
    }
    if (ts.mig_id && !ts.take_id) take_begin(ts.mig_id, ts.mig_mask);
    if (ts.take_id) {
        take_frame();
        return;
    }
    if (ts.scan) {
        scan_frame();
        if (!ts.scan && !ts.again_at && ts.scan_kinds == 3u) ts.known = 1;
        if (!ts.scan && !ts.again_at && ts.all) {         // the tape left has been looked at whole
            ts.all = 0;
            ts.who = 0;
        }
        return;
    }
    if (!ts.asked) {
        if (on && ts.who && !ts.aside && (ts.load_waits || (ts.tape && ts.tape != ts.who))) {
            u32 first = ts.own_tape != ts.who ? 0u : raws_before();
            if (ts.raw_at || first) {                     // left before the recordings it is to keep too were copied
                raws_frame(first);
                return;
            }
            ts.all = 1;
            scan_begin(3);
            return;
        }
        u32 id = ts.copy_to ? ts.copy_to : ts.load_waits ? 0u : ts.tape;
        u32 due = ts.copy_to ? raws_due() : 0u;           // a copied tape's own recordings first
        if (id && ts.own_tape != id && !due) {
            if (ts.who && ts.who != id) return;
            if (ts.bring && files_on() && id == ts.tape && !ts.copy_to) {
                if (!bring_frame()) return;
            }
            tape_open(id);
            return;
        }
        if (ts.tape && !ts.load_waits && ts.own_tape == ts.tape && !ts.known) {   // before any load
            if (on && !ts.who) ts.who = ts.tape;
            for (u32 k = 0; k < 2u; ++k) (void)slots_moved(k);
            scan_begin(3);
            return;
        }
        if (on && ts.tape && !ts.load_waits && ts.own_tape == ts.tape) {
            if (!ts.who) ts.who = ts.tape;
            u32 keep = ts.keep_first || !raws_due() ? to_keep() : 0u;     // those whose recording is another tape's still: in one go
            u32 kinds = kinds_of(ts.bulk ? ts.adopt & 1u << slot_in_use() : ts.adopt | keep);   // the loads first
            if (kinds) {
                if (!ts.bulk) ts.keep_first = 0;
                for (u32 k = 0; k < 2u; ++k)
                    if (kinds & (1u << k)) (void)slots_moved(k);   // looked at from here on
                scan_begin(kinds);
                return;
            }
            if (!ts.bulk && ts.moved && ts.live >= ts.quiet_at) {
                ts.moved = 0;
                kinds = kinds_of(ts.user);
                for (u32 k = 0; k < 2u; ++k)
                    if (slots_moved(k)) kinds |= 1u << k;
                if (kinds) scan_begin(kinds);
                return;
            }
        }
    }
    u32 due = raws_due();
    if (ts.raw_at || (due && !ts.io.on)) {
        raws_frame(due);
        return;
    }
    if (ts.copy_to && ts.own_tape == ts.copy_to) {
        copy_frame();
        return;
    }
    if (!ts.moved) tidy_frame();
}

// Nothing while the disk mode is open. The journal and the tape's id from the second frame on; the rest 3 s after it.
extern "C" void tape_sounds_part_frame(const Op1fFrame* now) OP1F_NAMED("tape_sounds_part_frame");
extern "C" void tape_sounds_part_frame(const Op1fFrame* now) {
    if (!now || now->bytes < (u32)FRAME_BYTES || !op1f_sounds_2 || !tidy_base()) return;
    u32 disk = now->disk ? 1u : 0u;
    if (!ts.started) {
        ts.started = 1;
        ts.last_ms = now->ms;
        ts.last_disk = disk;
        ts.last_mode = now->mode;
        return;
    }
    u32 passed = now->ms - ts.last_ms;
    ts.last_ms = now->ms;
    if (!disk && !ts.last_disk) ts.live += passed;        // the disk mode's time counts toward no limit
    if (disk) {
        tidy_back();
        ts.last_disk = disk;
        return;
    }
    if (ts.last_disk) files_back();
    ts.last_disk = disk;
    ts.filed = 0;
    if (!ts.state_read) {
        if (!state_read()) return;
        ts.state_read = 1;
        ts.was = ts.seen;                                 // the last tape of the sitting before
    }
    tape_told();
    want_look(now);
    u32 files = files_on() ? 1u : 0u;
    if (files != ts.files_on) {
        ts.files_on = files;
        ts.ids_known = ts.ids_held = ts.ids_at = ts.ids_pass = 0;
    }
    if (files && !ts.load_waits && ts.first_read && !ts.set_waits) ids_frame();
    if (ts.live >= (u32)SETTLE_MS) work();
    state_flush();
}

// ---------------------------------------------------------------- the note "sounds" (tape recall 6)

// For the note tape_recall.cpp paints, while LOAD SLOTS or SAVE SLOTS is ALL: 1 from the opening of a tape with sounds to load or to
// keep until all of it is done, their recordings' copies among it. *landed: the slots done (bit i: synth i, drum i - 8);
// *newest: the last one, 16 for none. From the display thread, after tape_sounds_part_frame.
extern "C" unsigned tape_sounds_part_landing(unsigned* landed, unsigned* newest) OP1F_NAMED("tape_sounds_part_landing");
extern "C" unsigned tape_sounds_part_landing(unsigned* landed, unsigned* newest) {
    if (!ts.note) return 0;
    u32 same_tape = ts.own_tape && ts.own_tape == ts.tape, keep = same_tape ? to_keep() | (ts.copy_to ? ts.copy_mask : 0u) : 0u;   // a copied tape's files among them
    if (!same_tape || ts.last_disk || !(ts.bulk | ts.asked | keep | raws_due() | ts.adopt) || ts.live - ts.note_at >= (u32)NOTE_MS || !note_wanted()) {
        ts.note = ts.note_landed = ts.note_newest = 0;
        return 0;
    }
    u32 lit = (u32)ALL_SLOTS & ~(ts.bulk | ts.asked | (keep & ~ts.copied) | raws_due()), fresh = lit & ~ts.note_landed;
    if (ts.note_landed)
        for (u32 i = 0; i < (u32)SLOTS; ++i)
            if (fresh & (1u << i)) ts.note_newest = i + 1u;
    ts.note_landed = lit;
    *landed = lit;
    *newest = ts.note_newest ? ts.note_newest - 1u : (u32)SLOTS;
    return 1;
}
