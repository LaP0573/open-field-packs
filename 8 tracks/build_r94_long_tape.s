/* R94 (8 tracks 31): the stubs of build_r94_long_tape.cpp. Every place is an 8-byte call unless said. */
.section .text
.align 2
/* 0x8fc21552, in the request for a chunk's slot: how many chunks a track may have. More of them on a long tape. */
.global op1f_slot_bound
.type op1f_slot_bound, STT_FUNC
op1f_slot_bound:
    P1.H = op1f_long_now;
    P1.L = op1f_long_now;
    R0 = [P1];
    CC = R0 == 0;
    P1 = 969 (X);
    IF CC JUMP 1f;
    CC = R0 == 1;
    P1 = 1938 (X);
    IF CC JUMP 1f;
    P1 = 3876 (X);
1:  R0 = P1;
    P1 = R5;
    CC = R0 <= R5;
    RTS;
.size op1f_slot_bound, .-op1f_slot_bound
/* 0x8fc2155c, next in the request: P0 = the table of slots. */
.global op1f_slots_p0
.type op1f_slots_p0, STT_FUNC
op1f_slots_p0:
    P0.H = op1f_slots;
    P0.L = op1f_slots;
    RTS;
.size op1f_slots_p0, .-op1f_slots_p0
/* 0x8fcadd8c, the disk mode's loop over a track's chunks behind its end: the same bound. */
.global op1f_mtp_chunks_bound
.type op1f_mtp_chunks_bound, STT_FUNC
op1f_mtp_chunks_bound:
    P1.H = op1f_long_now;
    P1.L = op1f_long_now;
    R0 = [P1];
    CC = R0 == 0;
    R5 = 969 (X);
    IF CC JUMP 1f;
    CC = R0 == 1;
    R5 = 1938 (X);
    IF CC JUMP 1f;
    R5 = 3876 (X);
1:
    R6 += 1;
    CC = R6 < R5;
    RTS;
.size op1f_mtp_chunks_bound, .-op1f_mtp_chunks_bound
/* 0x8c0c1bbe, the tape's file: R3 = [the head]; the next instruction shifts it into R1 by 6. */
.global op1f_long_head_r3
.type op1f_long_head_r3, STT_FUNC
op1f_long_head_r3:
    LINK 0;
    SP += -12;
    CALL op1f_long_save_head;
    SP += 12;
    UNLINK;
    R0 <<= 6;
    R3 = R0;
    RTS;
.size op1f_long_head_r3, .-op1f_long_head_r3
/* 0x8f00a788, a jump: the lift of one track's clip, a whole one. A clip of more than six minutes goes the way of the lift of
 * all (the same command, its one track in it): that one cuts the clips at both ends first. Else the firmware's, by the room. */
.global op1f_lift_one
.type op1f_lift_one, STT_FUNC
op1f_lift_one:
    [--SP] = RETS;
    [--SP] = R0;
    SP += -12;
    CALL op1f_long_lift;                    /* 1: it was longer */
    SP += 12;
    R1 = R0;
    R0 = [SP++];
    RETS = [SP++];
    CC = R1 == 0;
    IF !CC JUMP .Llift_cut;
    P2.H = op1f_lift_one_room;
    P2.L = op1f_lift_one_room;
    JUMP (P2);
.Llift_cut:
    P2.H = op1f_lift_all;
    P2.L = op1f_lift_all;
    JUMP (P2);
.size op1f_lift_one, .-op1f_lift_one
.section .bss
.balign 4
.global op1f_lift_one_room
.type op1f_lift_one_room, STT_OBJECT
op1f_lift_one_room:
    .space 24
.size op1f_lift_one_room, .-op1f_lift_one_room
