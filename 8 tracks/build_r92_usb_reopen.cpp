// Made for OS 1.7.3 from this source's OS 1.7.0 form; every address the code uses is 1.7.3's; an address in a comment that the code does not use may still be 1.7.0's.
// Step R92, the pack 8 tracks (version 29): a recording over USB keeps its channels when the computer opens the unit again.
//
// While a computer records, a packet of sound waits in the USB chip for the computer to fetch it. When the recording ends,
// the last one stays there, and the next recording starts on top of it: every channel of it can then stand a few places
// further on, by the same number until it ends. By its code the unit does so without this pack too (not tried).
//
// Mended where the stream is closed: the waiting packet is thrown away there, a copy into the chip that still runs is
// stopped, and the chip's word that a packet was sent is not listened to until the next stream starts it again. After that
// the chip is as it is at the first opening after a start. The bit "a packet is ready" is left out of what is written with
// "throw away": the two together keep the packet that waits.
//
// How it is called. The port's record holds the function that is told of its events, a stream opened or closed among them.
// op1f_usb_reopen_frame, once a frame, puts op1f_usb_sound_event there where the firmware's own function stands, so after
// a start and after each change of USB MODE; every event goes on to the firmware's. Another function there is left alone.
// No place of the firmware's code is changed.
//
// Threads: op1f_usb_sound_event in the USB driver's task and in its interrupt (no log there), op1f_usb_reopen_frame on the
// display thread. Compiled for the PC with OP1F_HOST by a harness (for tests this tree does not hold) whose stand-ins for
// the names below come before it.

#include "build_r6e_card.h"

typedef unsigned int u32;
typedef unsigned short u16;

#ifndef OP1F_HOST
typedef int (*SoundEventFn)(u32 port, u32 event, u32 value);
#define STOCK_SOUND_EVENT ((SoundEventFn)0x8d4e59f8u)       // the firmware's function for the port's sound events
#define STOCK_EVENT_WORD ((u32)STOCK_SOUND_EVENT)
#define OUR_EVENT_WORD ((u32)&op1f_usb_sound_event)
#define EVENT_AT(port) ((volatile u32*)((port) + PORT_EVENT))
#define SOUND_PORT (*(volatile u32*)0x08014f84u)            // the port's record, 0 while the USB driver is stopped
#define CHIP_SENT_HEARD 0x200d0006u                         // a bit for each endpoint: its "packet sent" interrupts the processor
#define CHIP_CONTROL 0x200d0152u                            // the control word of endpoint 5, the sound to the computer
#define CHIP_COPY 0x200d0254u                               // the control word of the copy that fills endpoint 5; 0 stops it
static inline u32 hold() { u32 was; asm volatile("cli %0;" : "=d"(was) : : "memory"); return was; }
static inline void let(u32 was) { asm volatile("sti %0;" : : "d"(was) : "memory"); }
static inline u32 chip_read(u32 at) {                       // the three nops: no read of the chip in the shadow of a branch
    u32 word;
    asm volatile("nop; nop; nop; %0 = w[%1] (z);" : "=d"(word) : "a"(at) : "memory");
    return word;
}
static inline void chip_write(u32 at, u32 word) { asm volatile("w[%0] = %1; ssync;" : : "a"(at), "d"(word) : "memory"); }
#endif

enum { PORT_EVENT = 0x158, EVENT_CAPTURE = 6 };             // the pointer in the record; the event "the sound to the computer opened (1) or closed (0)"
enum { READY = 0x0001, HOLDS = 0x0002, THROW_AWAY = 0x0008, SETTINGS = 0xff00, ENDPOINT = 1 << 5, TRIES = 4, LOG_BUDGET = 8 };

extern "C" volatile u32 op1f_usb_dropped OP1F_NAMED("op1f_usb_dropped");       // how many closings left a packet that was thrown away
extern "C" volatile u32 op1f_usb_kept OP1F_NAMED("op1f_usb_kept");             // and how many left one that would not go
volatile u32 op1f_usb_dropped, op1f_usb_kept;
static u32 told_dropped, told_kept, log_budget = LOG_BUDGET;
static const char LOG_FILE[] = "../src/main/op1f_usb_reopen.cpp";

static void throw_waiting_away() {
    const u32 was = hold();
    chip_write(CHIP_COPY, 0);
    u32 word = chip_read(CHIP_CONTROL);
    const u32 waited = word & (READY | HOLDS);
    for (u32 i = 0; i < TRIES && (word & (READY | HOLDS)); ++i) {
        chip_write(CHIP_CONTROL, (word & SETTINGS) | THROW_AWAY);
        word = chip_read(CHIP_CONTROL);
    }
    chip_write(CHIP_SENT_HEARD, chip_read(CHIP_SENT_HEARD) & ~(u32)ENDPOINT);
    let(was);
    if (word & (READY | HOLDS)) ++op1f_usb_kept;
    else if (waited) ++op1f_usb_dropped;
}

extern "C" int op1f_usb_sound_event(u32 port, u32 event, u32 value) OP1F_NAMED("op1f_usb_sound_event");
extern "C" int op1f_usb_sound_event(u32 port, u32 event, u32 value) {
    if (event == EVENT_CAPTURE && value == 0) throw_waiting_away();
    return STOCK_SOUND_EVENT(port, event, value);
}

// Once a frame, inside the pack's frame function (eight_tracks_frame).
extern "C" void op1f_usb_reopen_frame() OP1F_NAMED("op1f_usb_reopen_frame");
extern "C" void op1f_usb_reopen_frame() {
    const u32 was = hold();                                 // the driver may be stopped, and its record given back, by another thread
    const u32 port = SOUND_PORT;
    if (port) {
        volatile u32* event = EVENT_AT(port);
        if (*event == STOCK_EVENT_WORD) *event = OUR_EVENT_WORD;
    }
    let(was);
    const u32 dropped = op1f_usb_dropped, kept = op1f_usb_kept;
    if ((dropped == told_dropped && kept == told_kept) || !log_budget) return;
    --log_budget;
    told_dropped = dropped;
    told_kept = kept;
    op1f_log(3, LOG_FILE, 1, "usb sound: the packet left at a recording's end thrown away, %u times, %u would not go", dropped, kept);
}
