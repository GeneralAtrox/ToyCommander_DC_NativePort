#include "tc_rt.h"

/* Call arguments with s[k] = the word @(4k,r15) at the moment of the call. */
static TcArgs stack_args(u32 sp)
{
    TcArgs args = {0};
    u32 k;

    for (k = 0; k < 8u; k++) {
        args.s[k] = rd32(sp + 4u * k);
    }
    return args;
}

void fn_8c02b026(void)
{
    TcArgs args;
    f32 fr2, fr3, fr4;
    u32 sp = 0x8cffe000u;
    u32 in_r13 = 0u, in_r12 = 0u, in_r11 = 0u, in_r10 = 0u, in_r9 = 0u, in_pr = 0u;
    u32 r2, r4, r5, r9, r10, r12, r13, ret;

    /* 8c02b026..8c02b034: mov.l r13..r9,@-r15; sts.l PR,@-r15 */
    sp -= 4u;
    wr32(sp, in_r13);
    sp -= 4u;
    wr32(sp, in_r12);
    sp -= 4u;
    wr32(sp, in_r11);
    sp -= 4u;
    wr32(sp, in_r10);
    sp -= 4u;
    wr32(sp, in_r9);
    sp -= 4u;
    wr32(sp, in_pr);

    r2 = rd32(0x8c0a5a6cu);
    r9 = 0xffffe700u;
    r12 = 0xff11429eu;
    r13 = 0u;

    if ((r2 & 0x00080000u) == 0u) {
        /* 8c02b042: bsr 0x8c02bbc2 */
        args = stack_args(sp);
        tc_call(0x8c02bbc2u, &args);

        r4 = rd32(0x8c0d3ce4u);
        sp -= 4u;
        wr32(sp, r13);
        sp -= 4u;
        wr32(sp, r12);

        /* 8c02b062: jsr 0x8c02872c */
        args = stack_args(sp);
        args.r[0] = r4;
        args.r[1] = 0u;
        args.r[2] = 1u;
        args.r[3] = r9;
        args.fr[0] = 1.0f;
        args.fr[1] = rdf32(0x8c02b098u);
        args.fr[2] = rdf32(0x8c02b07cu);
        args.fr[3] = rdf32(0x8c02b094u);
        tc_call(0x8c02872cu, &args);

        /* 8c02b068: bra 0x8c02b0cc, delay slot add #8,r15 */
        sp += 8u;
        r10 = 0x7fffffffu;
    } else {
        /* 8c02b0a8 */
        sp -= 4u;
        wr32(sp, r13);
        sp -= 4u;
        wr32(sp, r12);

        /* 8c02b0c4: jsr 0x8c02872c */
        args = stack_args(sp);
        args.r[0] = rd32(0x8c0d3cbcu);
        args.r[1] = 0u;
        args.r[2] = 1u;
        args.r[3] = r9;
        args.fr[0] = 1.0f;
        args.fr[1] = rdf32(0x8c02b1c0u);
        args.fr[2] = rdf32(0x8c02b1bcu);
        args.fr[3] = rdf32(0x8c02b1b8u);
        tc_call(0x8c02872cu, &args);

        /* 8c02b0c8: add #8,r15 */
        sp += 8u;
        r10 = 0x50ffffffu;
    }

    /* 8c02b0cc: jsr 0x8c02855e */
    args = stack_args(sp);
    tc_call(0x8c02855eu, &args);

    /* 8c02b0e8: jsr 0x8c0511a2 */
    args = stack_args(sp);
    args.r[0] = r10;
    args.fr[0] = rdf32(0x8c02b1e4u);
    args.fr[1] = rdf32(0x8c02b1e0u);
    args.fr[2] = rdf32(0x8c02b1dcu);
    args.fr[3] = rdf32(0x8c02b1d8u);
    args.fr[4] = rdf32(0x8c02b1d4u);
    tc_call(0x8c0511a2u, &args);

    /* 8c02b0ec: fldi1 fr4; fadd fr4,fr4 */
    fr4 = 1.0f;
    fr4 = fr4 + fr4;

    /* 8c02b0f6: bsr 0x8c02acc8 */
    args = stack_args(sp);
    args.r[0] = r12;
    args.r[1] = r12;
    args.fr[0] = fr4;
    args.fr[1] = rdf32(0x8c02b1ecu);
    tc_call(0x8c02acc8u, &args);

    /* 8c02b102: bsr 0x8c02acc8 */
    args = stack_args(sp);
    args.r[0] = r9;
    args.r[1] = 0xffff6600u;
    args.fr[0] = 0.0f;
    args.fr[1] = rdf32(0x8c02b1b8u);
    tc_call(0x8c02acc8u, &args);

    /* 8c02b10a: jsr 0x8c028e94 */
    args = stack_args(sp);
    args.r[0] = 0x00002aaau;
    tc_call(0x8c028e94u, &args);

    /* 8c02b110..8c02b11c: r12 = (*0x8c0a61a4 == 0x27) ? 0x20 : r13 */
    if (rd32(0x8c0a61a4u) == 0x27u) {
        r12 = 0x20u;
    } else {
        r12 = r13;
    }

    /* 8c02b126: mov.l r3,@-r15 with r3 = 4000 */
    sp -= 4u;
    wr32(sp, 0x00000fa0u);

    r2 = rd32(0x8c0a619cu);
    fr2 = rdf32(0x8c02b1bcu);
    fr3 = (f32)(s32)r2;
    r2 = rd32(0x8c0a6198u);
    fr3 = fr3 * fr2;
    r5 = (u32)sh4_ftrc(fr3);
    r5 = r5 + 0x56u;
    fr3 = (f32)(s32)r2;
    fr3 = fr3 * fr2;
    r4 = (u32)sh4_ftrc(fr3);
    r4 = r4 + r12;
    r4 = r4 + 146u;

    /* 8c02b14c: jsr 0x8c0299a4 */
    args = stack_args(sp);
    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = 100u;
    args.r[3] = 100u;
    tc_call(0x8c0299a4u, &args);

    /* 8c02b150: add #4,r15 */
    sp += 4u;

    /* 8c02b15e: jsr 0x8c061180 */
    args = stack_args(sp);
    args.r[0] = 0x8c0cbf48u;
    args.r[1] = 0x00003447u;
    args.r[2] = 0u;
    args.r[3] = 0u;
    args.fr[0] = rdf32(0x8c02b1bcu);
    tc_call(0x8c061180u, &args);

    /* 8c02b168: jsr 0x8c05078c, result in r0 */
    args = stack_args(sp);
    args.r[0] = 0x8c0cbf24u;
    args.r[1] = rd32(0x8c0a76c4u);
    ret = tc_call(0x8c05078cu, &args);

    /* 8c02b16e..8c02b17a: skip unless *0x8c0a61ac != 0 and (ret & 1) != 0 */
    r2 = rd32(0x8c0a61acu);
    if (r2 != 0u && (ret & 1u) != 0u) {
        /* 8c02b17e */
        wr32(0x8c0a61acu, r13);

        /* 8c02b18a: jsr 0x8c0286f8 */
        args = stack_args(sp);
        args.r[0] = 0x8c0cbf24u;
        args.r[1] = 0x8c0cbf78u;
        args.r[2] = rd32(0x8c0cbf74u);
        args.r[3] = rd32(0x8c0a76c4u);
        tc_call(0x8c0286f8u, &args);
    }

    /* 8c02b196: jsr 0x8c028f6a, delay slot add #8,r5 */
    args = stack_args(sp);
    args.r[0] = 0x8c0cbf24u;
    args.r[1] = rd32(0x8c0cbfbcu) + 8u;
    tc_call(0x8c028f6au, &args);

    /* 8c02b19c..8c02b1a0 */
    r2 = rd32(0x8c0a5a6cu);
    r2 = r2 & 0xfff7ffffu;
    wr32(0x8c0a5a6cu, r2);
}
