// The disk mode's part of the pack `tape recall`, version 12: while the setting IMPORT/EXPORT is on (off from the
// start), a tape's folder on the computer also shows the sounds kept with that tape, beside tape.json and its tracks:
// synth_1.json to synth_8.json and drum_1.json to drum_8.json, by the number of the slot's key, and the recording of a
// sampler or a kit under the same name with .raw.
//
// Each is the pack's own file (tape_sounds.cpp, t<N>/), read through the firmware's own file class: nothing is copied for
// it. A name the computer brings that the tape does not keep yet goes to in<P>/ (P the tape's place, 0 to 7), and
// tape_sounds.cpp takes it over when that tape is loaded, or at once for the one loaded, after a look at what it holds:
// so nothing half written is ever loaded, and a tape copied back to the unit gets its sounds under an id of its own.
//
// Two places of the firmware, each an 8-byte jump to a stub of tape_files.s (profile.json says which, in words and sums).
// They were chosen so that `8 tracks`, which changes both functions too, keeps its own. The idea and the file class's
// calls are Reverdy-Carrasco's, from save mod 13.
//
// Both functions run on the thread that serves the disk mode. The pack's frame function does nothing while it is open.

#include "build_r6e_card.h"

typedef unsigned int u32;
typedef void* (*AddFileFn)(void* folder, const char* name);          // the file's node, or 0
typedef void* (*HeapFn)(u32 bytes);
typedef void (*FileCtorFn)(void* object, const char* path);           // the file class's constructor
typedef int (*FileSizeFn)(const char* path);
typedef int (*OpenFn)(const char* path, const char* mode);
typedef void (*CloseFn)(int handle);
typedef int (*TapePlaceFn)(void* behaviour);                          // a tape folder's place in the tape list, from 0, or -1
typedef int (*MakeFoldersFn)(const char* path);
#define STOCK_ADD_FILE ((AddFileFn)0x8fcaed68u)
#define STOCK_HEAP ((HeapFn)0x8d4e63bcu)
#define STOCK_FILE_CTOR ((FileCtorFn)0x8fcbabb8u)
#define STOCK_FILE_SIZE ((FileSizeFn)0x8c051f9cu)
#define STOCK_OPEN ((OpenFn)0x8fcba988u)
#define STOCK_CLOSE ((CloseFn)0x8fcba8acu)
#define STOCK_TAPE_PLACE ((TapePlaceFn)0x8fcbaebcu)
#define STOCK_MAKE_FOLDERS ((MakeFoldersFn)0x8c05206cu)

enum { PATH = 96, NAME = 16, FILE_OBJECT_BYTES = 0x40, PLACES = 8, SLOTS = 16 };

// tape_sounds.cpp: 1 while the setting is on; the path of a sound's file of the tape at a place, `end` ".json" or ".raw":
// with `kept` 1 the tape's own, when it is there; else 0 the path where one brought goes; -1 no such place.
extern "C" int tape_sounds_part_shown(void) OP1F_NAMED("tape_sounds_part_shown");
extern "C" int tape_sounds_part_path(int place, unsigned slot, const char* end, int kept, char* path) OP1F_NAMED("tape_sounds_part_path");

static int adding;                                        // the folder's builder asks for the files kept; every other search is the computer's, for a file it brings

static const char* const ENDS[2] = { ".raw", ".json" };

static u32 put(char* out, u32 at, const char* text) {
    while (*text) out[at++] = *text++;
    out[at] = 0;
    return at;
}

static int same(const char* a, const char* b) {
    while (*a && *a == *b) {
        ++a;
        ++b;
    }
    return *a == *b;
}

static void name_of(char* out, u32 slot, const char* end) {
    u32 at = put(out, 0, slot >= 8u ? "drum_" : "synth_");
    out[at++] = (char)('1' + (slot & 7u));
    put(out, at, end);
}

// From the stub in the builder of a tape's folder: the sounds kept with it.
extern "C" void tape_files_add(void* folder, int tape) OP1F_NAMED("tape_files_add");
extern "C" void tape_files_add(void* folder, int tape) {
    if (!folder || !tape_sounds_part_shown()) return;
    char path[PATH], name[NAME];
    for (u32 slot = 0; slot < (u32)SLOTS; ++slot)
        for (u32 e = 0; e < 2u; ++e) {
            if (tape_sounds_part_path(tape - 1, slot, ENDS[e], 1, path) != 1) continue;
            name_of(name, slot, ENDS[e]);
            adding = 1;
            STOCK_ADD_FILE(folder, name);                 // which asks tape_files_find for the file
            adding = 0;
        }
}

// From the stub in the search of a tape folder's file by its name: a file object, or 0 for a name that is not ours.
extern "C" void* tape_files_find(void* behaviour, const char* name) OP1F_NAMED("tape_files_find");
extern "C" void* tape_files_find(void* behaviour, const char* name) {
    if (!behaviour || !name || (name[0] != 's' && name[0] != 'd') || !tape_sounds_part_shown()) return 0;
    char path[PATH], ours[NAME];
    for (u32 slot = name[0] == 'd' ? 8u : 0u, last = slot + 8u; slot < last; ++slot)
        for (u32 e = 0; e < 2u; ++e) {
            name_of(ours, slot, ENDS[e]);
            if (!same(ours, name)) continue;
            int there = tape_sounds_part_path(STOCK_TAPE_PLACE(behaviour), slot, ENDS[e], adding, path);
            if (there < 0) return 0;
            if (!there) {                                 // brought by the computer: a place for it first
                STOCK_MAKE_FOLDERS(path);
                int handle = STOCK_OPEN(path, "w+b");
                if (handle < 0) return 0;
                STOCK_CLOSE(handle);
            }
            void* object = STOCK_HEAP((u32)FILE_OBJECT_BYTES);
            if (object) STOCK_FILE_CTOR(object, path);
            return object;
        }
    return 0;
}
