#include "tc_rt.h"

/* Fills the callee's stack arguments: s[i] = the word at @(4*i,r15) at the call. */
static void load_stack_args(TcArgs *ta, u32 sp)
{
    u32 i;
    for (i = 0; i < 8; i++) {
        ta->s[i] = rd32(sp + 4 * i);
    }
}

u32 fn_8c046c6c(s32 param_r4, s32 param_r5, s32 param_r6, u32 param_r7)
{
    /* r15 after the prologue: entry r15 is 0x8cffe000, minus 7 pushes and add #-0x38 */
    const u32 sp = 0x8cffdfac;
    u32 d = param_r7;
    u32 iv3, r9, p5, p15, p16, idx, slot, node, r13, flags, v108, d30, result;
    f32 cand, best;
    TcArgs ta = {0};

    /* prologue: push r13..r8 (PR is not readable from here, so its slot is left alone) */
    wr32(sp + 0x50, sh4_r(13));
    wr32(sp + 0x4c, sh4_r(12));
    wr32(sp + 0x48, sh4_r(11));
    wr32(sp + 0x44, sh4_r(10));
    wr32(sp + 0x40, sh4_r(9));
    wr32(sp + 0x3c, sh4_r(8));

    wr32(sp + 0xc, (u32)param_r4);
    wr32(sp + 0x8, (u32)param_r5);
    wr32(sp + 0x4, (u32)param_r6);
    best = rdf32(d + 0x20);
    iv3 = rd32(d);
    wrf32(sp, best);

    p5 = rd32(rd32(0x8c0c78a0) + 0xcc);
    p16 = rd32(p5 + 0x40);
    p15 = rd32(p5 + 0x3c);
    idx = (u32)param_r4 + (u32)param_r5 * p15 + (u32)param_r6 * p16 * p15;
    slot = p5 + 0xac + idx * 12;

    r9 = 0;
    for (node = rd32(slot); node != 0; node = rd32(node)) {
        if (rd32(node + 8) != 1) {
            continue;
        }
        r13 = rd32(node + 4);
        if (rd32(r13 + 0x6c) == rd32(p5)) {
            continue;
        }
        wr32(r13 + 0x6c, rd32(p5));
        if (iv3 == r13) {
            continue;
        }
        flags = rd32(r13 + 0x64);
        if ((flags & 2) != 0) {
            continue;
        }
        if ((flags & 4) == 0) {
            continue;
        }
        if ((flags & 0x20) != 0) {
            continue;
        }

        v108 = rd32(r13 + 0x108);
        wr32(sp + 0x10, v108);
        ta.r[0] = v108;
        ta.r[1] = sp + 0x2c;
        ta.r[2] = d + 4;
        ta.r[3] = d + 0x10;
        load_stack_args(&ta, sp);
        cand = tc_callf(0x8c05ff2c, &ta);

        if (rdf32(sp) > cand) {
            wrf32(sp, cand);
            wr32(sp + 0x20, rd32(sp + 0x2c));
            wr32(sp + 0x24, rd32(sp + 0x30));
            wr32(sp + 0x28, rd32(sp + 0x34));
            r9 = r13;
        }
    }

    if (r9 != 0) {
        if (rdf32(d + 0x20) > rdf32(sp)) {
            wr32(d + 0x24, rd32(sp + 0x20));
            wr32(d + 0x28, rd32(sp + 0x24));
            wr32(d + 0x2c, rd32(sp + 0x28));
            wrf32(d + 0x20, rdf32(sp));
            wr32(d + 0x30, r9);
        }
    }

    d30 = rd32(d + 0x30);
    result = 1;
    if (d30 != 0) {
        ta.r[0] = sp + 0x14;
        ta.r[1] = d + 0x24;
        ta.r[2] = d + 4;
        ta.r[3] = d + 0x10;
        load_stack_args(&ta, sp);
        (void)tc_call(0x8c04365e, &ta);

        if (rd32(sp + 0x14) == rd32(sp + 0xc) &&
            rd32(sp + 0x18) == rd32(sp + 0x8) &&
            rd32(sp + 0x1c) == rd32(sp + 0x4)) {
            result = 0;
        }
    }

    return result;
}
