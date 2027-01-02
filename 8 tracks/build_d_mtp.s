/* Made for OS 1.7.3 from this source's OS 1.7.0 form; every address the code uses is 1.7.3's; an address in a comment that the code does not use may still be 1.7.0's. */
/* Build D, step D2: the disk mode's track files for tracks 5 and 6 (OS 1.7.0+0). The USB disk is an MTP
 * device (src/usb/mtp): each tape's folder lists tape.json, readme.txt and track_N.wav, rendered from and
 * imported into the tape partition through tape_open, tape_io_read/write and tape_close, which the module
 * already serves for six tracks. What still says four is in five places; each is an 8-byte JUMP.a hook that
 * lands here with the registers as stock left them. Logic (one name helper) in build_d_mtp.cpp. Since version 19
 * two more hooks serve the files of tracks 5 to 8 (the last two below): a CALL.a for their length and a JUMP.a
 * past the tail step.
 *
 *      folder population  0x8fcaf730   the test of the loop's count against four, and the jump back into the loop
 *                         (basset_device.cpp: the loop that adds track_%i.wav for i = 1..4 to a tape's
 *                         folder: the bound becomes 6; continue at 0x8fcaf738, or back into the loop)
 *      name lookup        0x8fcbbb86   the test of the comparison's answer, and the first steps of the way out
 *                         (tape_behavior.cpp: after the strcmp with "track_4.wav", R7 = the name: a match
 *                         continues at 0x8fcbbb96, where the track is the name's digit minus '1'; the module
 *                         also matches track_5.wav and track_6.wav there; anything else leaves through
 *                         stock's not-found epilogue at 0x8fcbbb8e; RETS is in the frame, LINK'ed)
 *      track file bound   0x8fcbb8b4   the test of the track's number against four
 *                         (tape_behavior.cpp:160 "track < 4"; R4 is reused by emmc_wav.h:29's compare at
 *                         0x8fcb9af4, so the one bound 6 serves both asserts; continue at 0x8fcbb8bc)
 *      partition name     0x8d4fb664   the test of the track's number against four
 *                         (the "tape%02d.raw" name helper's "track < 4" assert; continue at 0x8d4fb66c)
 *      unmap_chunk        0x8fc22750  -> its room, then 0x8fc20c68
 *                         (tape_snapshots.cpp: tracks 0-3 continue in stock, 4-5 go to op1f_ext_unmap_chunk;
 *                         the import's finalize unmaps every chunk after the imported audio with it)
 *      track length       0x8fcbb900   the path picked and the call of 0x8fcbaf68(path, track), the end of the
 *                         track's last clip in the tape json's "clips" (version 19, issue #39: the clips of
 *                         tracks 5 to 8 stand in "op1f_clips" since K4, so the files of 5 to 8 came out empty);
 *                         a CALL.a of op1f_mtp_track_stop_call, which reads both lists
 *      file's tail        0x8fcadcc2   the track file's open and close: the zeros written past the length and the
 *                         chunks freed after it, skipped for tracks 5 to 8 (version 19: with a length, that work
 *                         wiped tracks 1 to 4 of the tape on a unit; op1f_mtp_tail_bound says how)
 *
 * The room (packs L3): the first four are hooks in the middle of a
 * function, which do what the instructions under them did with another bound, and stay. The fifth stands at a
 * function's entry. Until L3 its stub ran the instructions the hook displaced itself, as a copy; now it holds none
 * of them and ends in a jump to its room: sixteen bytes of the pack's zeroed data into which the base copies those
 * instructions from the running firmware, with a jump back behind them, before it writes the hook
 * (module/build_m4_loader.cpp, make_trampoline; the table entry names the room). The displaced instructions end in
 * a compare of the track with zero, which stock branches on further down: it runs in the room, after this stub's
 * own compare. P2, the register the stub jumps through, is the one it jumped through before.
 */
.set POPULATE_CONTINUE,     0x8fcaf738
.set POPULATE_LOOP,         0x8fcaf70c
.set NAME_FOUND,            0x8fcbbb96
.set NAME_NOT_FOUND,        0x8fcbbb8e
.set FILE_TRACK_CONTINUE,   0x8fcbb8bc
.set FILE_TRACK_ASSERT,     0x8fcbba20
.set PARTITION_CONTINUE,    0x8d4fb66c
.set PARTITION_ASSERT,      0x8d4fb6c0

.section .text
.align 2

.global op1f_mtp_populate_bound
.type op1f_mtp_populate_bound, STT_FUNC
op1f_mtp_populate_bound:
    R3 = 8;                             /* the four displaced stock instructions, with the bound 8 (F2) */
    CC = R6 < R3;
    IF !CC JUMP .Lpopulate_end;
    R3 = 4;                             /* R93: behind the fourth, whether the tape has eight: R4 is its number, 1 to 8 */
    CC = R6 == R3;
    IF !CC JUMP .Lpopulate_loop;
    R0 = R4;
    R0 += -1;
    SP += -12;
    CALL op1f_eight_at;
    SP += 12;
    CC = R0 == 0;
    IF !CC JUMP .Lpopulate_loop;
.Lpopulate_end:
    R0 = [FP - 0x68];
    P2.H = POPULATE_CONTINUE;
    P2.L = POPULATE_CONTINUE;
    JUMP (P2);
.Lpopulate_loop:
    P2.H = POPULATE_LOOP;
    P2.L = POPULATE_LOOP;
    JUMP (P2);
.size op1f_mtp_populate_bound, .-op1f_mtp_populate_bound

.global op1f_mtp_name_bound
.type op1f_mtp_name_bound, STT_FUNC
op1f_mtp_name_bound:
    CC = R0 == 0;                       /* the strcmp with "track_4.wav" */
    IF CC JUMP .Lname_found;
    R1 = R6;                            /* R93: the folder, for its tape */
    R0 = R7;                            /* the name */
    CALL op1f_mtp_extra_name;           /* 1 for track_5.wav and track_6.wav; R5-R7 preserved */
    CC = R0 == 0;
    IF !CC JUMP .Lname_found;
    SP += 0xc;                          /* the displaced start of stock's not-found epilogue */
    (R7:5) = [SP++];
    P2.H = NAME_NOT_FOUND;
    P2.L = NAME_NOT_FOUND;
    JUMP (P2);
.Lname_found:
    P2.H = NAME_FOUND;
    P2.L = NAME_FOUND;
    JUMP (P2);
.size op1f_mtp_name_bound, .-op1f_mtp_name_bound

.global op1f_mtp_file_track_bound
.type op1f_mtp_file_track_bound, STT_FUNC
op1f_mtp_file_track_bound:
    R4 = 8;                             /* the four displaced stock instructions, with the bound 8 (F2) */
    CC = R5 < R4;
    IF !CC JUMP .Lfile_track_assert;
    R0 = R7;
    P2.H = FILE_TRACK_CONTINUE;
    P2.L = FILE_TRACK_CONTINUE;
    JUMP (P2);
.Lfile_track_assert:
    P2.H = FILE_TRACK_ASSERT;
    P2.L = FILE_TRACK_ASSERT;
    JUMP (P2);
.size op1f_mtp_file_track_bound, .-op1f_mtp_file_track_bound

.global op1f_mtp_partition_bound
.type op1f_mtp_partition_bound, STT_FUNC
op1f_mtp_partition_bound:
    R0 = 8;                             /* the four displaced stock instructions, with the bound 8 (F2) */
    CC = R5 < R0;
    IF !CC JUMP .Lpartition_assert;
    R6 += 1;
    P2.H = PARTITION_CONTINUE;
    P2.L = PARTITION_CONTINUE;
    JUMP (P2);
.Lpartition_assert:
    P2.H = PARTITION_ASSERT;
    P2.L = PARTITION_ASSERT;
    JUMP (P2);
.size op1f_mtp_partition_bound, .-op1f_mtp_partition_bound

.global op1f_unmap_chunk
.type op1f_unmap_chunk, STT_FUNC
op1f_unmap_chunk:
    CC = R0 < 4 (IU);
    IF !CC JUMP .Lunmap_ext;
    P2.H = op1f_long_now;               /* R94: on a long tape a chunk past six minutes stands in another table */
    P2.L = op1f_long_now;
    R3 = [P2];
    CC = R3 == 0;
    IF CC JUMP .Lunmap_stock;
    P2.H = op1f_long_unmap;
    P2.L = op1f_long_unmap;
    JUMP (P2);
.global op1f_stock_unmap
.type op1f_stock_unmap, STT_FUNC
op1f_stock_unmap:
.Lunmap_stock:
    P2.H = op1f_unmap_chunk_room;       /* the instructions the hook displaced, then 0x8fc20c68 */
    P2.L = op1f_unmap_chunk_room;
    JUMP (P2);
.Lunmap_ext:                            /* R94: nobody unmaps tracks 5 to 8 of a long tape: they are its second half */
    P2.H = op1f_long_now;
    P2.L = op1f_long_now;
    R3 = [P2];
    CC = R3 == 0;
    IF CC JUMP .Lunmap_ext_go;
    RTS;
.Lunmap_ext_go:
    P2.H = op1f_ext_unmap_chunk;
    P2.L = op1f_ext_unmap_chunk;
    JUMP (P2);
.size op1f_unmap_chunk, .-op1f_unmap_chunk

/* Version 19 (issue #39): in place of the eight bytes at 0x8fcbb900, where the function that makes a track file
 * picks the text of the tape json's path (held in its string object, or behind it when it is long) into R0 and
 * then calls 0x8fcbaf68(path, track) for the track's length. R1 holds the track already. The stub picks the path
 * as stock does, with the flag the compare above it left (a CALL.a changes no flag and not SP), and calls
 * op1f_mtp_track_stop (build_k_clips.cpp) in place of stock's function; R0 comes back with the length, as from
 * stock's. The function at the site is LINKed (its RETS is in its frame), and R0 to R3, P0 to P2 and the flags
 * are dead behind the call, as behind stock's. */
.global op1f_mtp_track_stop_call
.type op1f_mtp_track_stop_call, STT_FUNC
op1f_mtp_track_stop_call:
    R3 = [SP + 0x30];                   /* the two displaced steps: the path's text, out of the object when long */
    IF CC R0 = R3;
    [--SP] = RETS;
    SP += -12;
    CALL op1f_mtp_track_stop;           /* (path, track): the end of the track's last clip, both lists */
    SP += 12;
    RETS = [SP++];
    RTS;
.size op1f_mtp_track_stop_call, .-op1f_mtp_track_stop_call

/* Version 19 (issue #39): in place of the eight bytes at 0x8fcadcc2, in the track file's method that runs when the
 * disk mode opens and closes a track file. There the method reads the file's track and, unless the track or the
 * tape is negative or the length is 0, writes zeros into the rest of the file's last chunk and frees every chunk
 * of the track after it (the firmware logs "Wrote zeros to partial chunk" and "Freeing chunks"). For tracks 5 to
 * 8 that work went through this pack's own write and unmap, which marked the map for saving while the disk mode
 * had the tape closed between two files; the save that followed wrote the empty map over tracks 1 to 4 of the
 * tape (seen on a unit with the first build of this fix, whose files of 5 to 8 were the first ever with a length).
 * With 18 and before, the files of 5 to 8 had no length and the method skipped the work for them.
 *
 * The stub loads the track as the method does and takes the method's own way past the work, the one it takes for
 * a negative track, for tracks 5 to 8 as well; tracks 1 to 4 go on to the method's next test of the tape. Both
 * places load R0 and set CC again before they use them; P2 is not used by the method. The cost: a file imported
 * onto track_5.wav to track_8.wav keeps whatever its last chunk held past the imported audio, and the chunks
 * after it (import onto tracks 5 to 8 is not supported: the manual says so). */
.set TAIL_TAPE_TEST,        0x8fcadccc
.set TAIL_SKIP,             0x8fcaddb2

.global op1f_mtp_tail_bound
.type op1f_mtp_tail_bound, STT_FUNC
op1f_mtp_tail_bound:
    R0 = [P4 + 0x7c];                   /* the file's track, as the displaced load had it */
    CC = R0 < 0;
    IF CC JUMP .Ltail_skip;             /* stock's own way for a negative track */
    CC = R0 <= 3;
    IF !CC JUMP .Ltail_skip;            /* tracks 5 to 8: the same way, nothing written or freed */
    P2.H = TAIL_TAPE_TEST;
    P2.L = TAIL_TAPE_TEST;
    JUMP (P2);
.Ltail_skip:
    P2.H = TAIL_SKIP;
    P2.L = TAIL_SKIP;
    JUMP (P2);
.size op1f_mtp_tail_bound, .-op1f_mtp_tail_bound

/* The room: zeroed data, which the base clears when it loads the pack and fills when it applies the table: the
 * eight bytes its trampoline copies and the eight of the jump back. */
.section .bss
.balign 4
.global op1f_unmap_chunk_room
.type op1f_unmap_chunk_room, STT_OBJECT
op1f_unmap_chunk_room:
    .space 16
.size op1f_unmap_chunk_room, .-op1f_unmap_chunk_room
