#include "tc_rt.h"

static f32 call_8c067fe0(u32 param_1, u32 param_2, u32 param_3, u32 param_4, f32 fr4, f32 fr5)
{
    TcArgs args = { { param_1, param_2, param_3, param_4 }, { fr4, fr5 }, { 0 }, { 0 } };
    return tc_callf(0x8c067fe0, &args);
}

void fn_8c0624fa(u32 param_1, u32 param_2, u32 param_3, u32 param_4)
{
    f32 fr0;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    s32 fpul;
    u32 r10 = param_2;
    u32 r9 = param_3;
    u32 r11 = param_4;

    fr4 = rdf32(param_1 + 0x10);
    fr5 = rdf32(param_1 + 0xc);
    fr0 = fr4;
    fr3 = fr5;
    fr3 = fr3 * fr5;
    fr2 = rdf32(0x8c062594);
    fr3 = fr0 * fr4 + fr3;
    fr3 = sh4_fsqrt_rm(fr3);
    fr4 = fr3;

    if (fr4 > fr2) {
        if (r10 != 0) {
            fr5 = rdf32(param_1 + 0x14);
            fr5 = -fr5;
            fr0 = call_8c067fe0(param_1, param_2, param_3, param_4, fr4, fr5);
            fr3 = rdf32(0x8c062598);
            fr0 = fr0 * fr3;
            fpul = sh4_ftrc(fr0);
            wr32(r10, (u32)fpul);
        }
        if (r9 != 0) {
            fr5 = rdf32(param_1 + 0x8);
            fr4 = rdf32(param_1 + 0x20);
            fr0 = call_8c067fe0(param_1, param_2, param_3, param_4, fr4, fr5);
            fr3 = rdf32(0x8c062598);
            fr0 = fr0 * fr3;
            fpul = sh4_ftrc(fr0);
            wr32(r9, (u32)fpul);
        }
        if (r11 != 0) {
            fr5 = rdf32(param_1 + 0xc);
            fr4 = rdf32(param_1 + 0x10);
            fr0 = call_8c067fe0(param_1, param_2, param_3, param_4, fr4, fr5);
            fr3 = rdf32(0x8c062598);
            fr0 = fr0 * fr3;
            fpul = sh4_ftrc(fr0);
            wr32(r11, (u32)fpul);
        }
    } else {
        if (r10 != 0) {
            fr5 = rdf32(param_1 + 0x14);
            fr5 = -fr5;
            fr0 = call_8c067fe0(param_1, param_2, param_3, param_4, fr4, fr5);
            fr3 = rdf32(0x8c06292c);
            fr0 = fr0 * fr3;
            fpul = sh4_ftrc(fr0);
            wr32(r10, (u32)fpul);
        }
        if (r9 != 0) {
            fr5 = rdf32(param_1 + 0x4);
            fr4 = rdf32(param_1);
            fr0 = call_8c067fe0(param_1, param_2, param_3, param_4, fr4, fr5);
            fr3 = rdf32(0x8c06292c);
            fr0 = fr0 * fr3;
            fpul = sh4_ftrc(fr0);
            wr32(r9, (u32)fpul);
        }
        if (r11 != 0) {
            wr32(r11, 0);
        }
    }
}
