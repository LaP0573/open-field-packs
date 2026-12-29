/* The pack `tape recall`, version 12: the disk mode's stubs of tape_files.cpp (OS 1.7.3+0). Each place is an 8-byte
 * JUMP.a that lands here with the registers as the firmware left them; profile.json names both in words and sums.
 *
 *   0x8fcaf6fa   the builder of a tape's folder, between its first file and its second: the load of an address into R1.
 *                R7 is the folder's node, R4 the tape's number from 1; both, R5 and R6 are kept by the C function. The
 *                frame holds more than the 12 bytes a call needs. R0 is loaded anew behind the place.
 *   0x8fcbbada   the search of a tape folder's file by its name, before its first comparison: the load of an address
 *                into R1. R6 is the folder's behaviour, R7 the name, R0 the name too. The frame holds 12 bytes for calls.
 *                With an object the stub leaves the search as the firmware's own ways out do.
 */
.set BUILDER_ON,   0x8fcaf702
.set BUILDER_TEXT, 0x8490fca8
.set SEARCH_ON,    0x8fcbbae2
.set SEARCH_TEXT,  0x8491a2f4

.section .text
.align 2

.global tape_files_builder
.type tape_files_builder, STT_FUNC
tape_files_builder:
    R0 = R7;
    R1 = R4;
    CALL tape_files_add;
    R1.H = BUILDER_TEXT;
    R1.L = BUILDER_TEXT;
    P2.H = BUILDER_ON;
    P2.L = BUILDER_ON;
    JUMP (P2);
.size tape_files_builder, .-tape_files_builder

.global tape_files_search
.type tape_files_search, STT_FUNC
tape_files_search:
    R0 = R6;
    R1 = R7;
    CALL tape_files_find;
    CC = R0 == 0;
    IF CC JUMP .Lsearch_on;
    SP += 0xc;
    (R7:5) = [SP++];
    UNLINK;
    RTS;
.Lsearch_on:
    R0 = R7;
    R1.H = SEARCH_TEXT;
    R1.L = SEARCH_TEXT;
    P2.H = SEARCH_ON;
    P2.L = SEARCH_ON;
    JUMP (P2);
.size tape_files_search, .-tape_files_search
