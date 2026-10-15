#include "tc_rt.h"

void fn_8c04b328(u32 param_r4, u32 param_r5, u32 param_r6, f32 param_fr4)
{
    u32 r4 = param_r4;
    u32 r5 = param_r5;
    u32 r6 = param_r6;
    u32 n;
    u32 i;
    u32 pe;
    u32 pc;
    f32 fr0;
    f32 fr2;
    f32 fr3;
    f32 fr4 = param_fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;

    fr5 = rdf32(r4 + 0x30);
    fr6 = rdf32(r4 + 0x34);

    if ((rd8(r4) & 1) == 0) {
        goto store_tail;
    }
    n = rd8(r4 + 3);
    if (n <= 1) {
        goto store_tail;
    }
    if (rdf32(r4 + 0x2c) > fr4) {
        goto early_out;
    }
    fr3 = rdf32(r4 + 0x2c + (n - 1) * 12);
    if (fr4 > fr3) {
        goto early_out;
    }

    wr32(0x8cffdff0, r4 + 0x2c);
    for (i = 1; i < 8; i++) {
        pe = r4 + 0x2c + (i - 1) * 12;
        pc = pe + 12;
        fr3 = rdf32(pc);
        if (fr4 > fr3) {
            continue;
        }

        fr8 = rdf32(pe);
        fr7 = rdf32(pc);
        fr7 = fr7 - fr8;
        fr5 = rdf32(pe + 4);
        fr6 = rdf32(pe + 8);
        if (fr7 == 0.0f) {
            goto store_tail;
        }
        fr4 = fr4 - fr8;
        fr8 = rdf32(pc + 4);
        fr8 = fr8 - fr5;
        fr4 = fr4 / fr7;
        fr7 = rdf32(pc + 8);
        fr7 = fr7 - fr6;
        fr0 = fr4;
        fr6 = fr0 * fr7 + fr6;
        fr5 = fr0 * fr8 + fr5;
        goto store_tail;
    }

store_tail:
    wrf32(r5, fr5);
    fr3 = rdf32(r4 + 8);
    fr3 = fr3 + fr6;
    wrf32(r6, fr3);
    return;

early_out:
    wrf32(r5, 0.0f);
    fr2 = rdf32(r4 + 8);
    wrf32(r6, fr2);
    return;
}
