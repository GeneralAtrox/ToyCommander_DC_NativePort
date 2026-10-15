#include "tc_rt.h"

static void fill_stack_args(TcArgs *a, u32 sp)
{
    u32 i;

    for (i = 0; i < 8; i++) {
        a->s[i] = rd32(sp + 4 * i);
    }
}

void fn_8c04281e(s32 param_r4)
{
    TcArgs a = {0};
    u32 p = (u32)param_r4;
    u32 sp = 0x8cffdfcc;
    u32 t0;
    u32 t1;
    f32 fr0;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;
    f32 fr10;

    t0 = rd32(p + 0x24);
    t1 = rd32(p + 0x28);
    wr32(sp + 0x1c, t0);
    wr32(sp + 0x20, t1);
    t1 = rd32(p + 0x2c);
    wr32(sp + 0x24, t1);
    wrf32(p + 0x0c, 0.0f);
    fr3 = rdf32(0x8c042914);
    wrf32(sp, fr3);

    for (;;) {
        fr3 = rdf32(sp);
        fr4 = rdf32(0x8c04291c);
        if (!(fr4 > fr3)) {
            break;
        }

        fr10 = rdf32(sp);
        fr9 = rdf32(p + 0x3c);
        fr7 = rdf32(p + 0x48);
        fr8 = rdf32(p + 0x40);
        fr6 = rdf32(p + 0x4c);
        fr0 = fr10;
        fr9 = fr0 * fr7 + fr9;
        fr4 = rdf32(p + 0x50);
        fr8 = fr0 * fr6 + fr8;
        fr5 = rdf32(p + 0x44);
        fr5 = fr0 * fr4 + fr5;
        wrf32(sp + 0x18, fr5);
        wrf32(sp + 0x14, fr8);
        wrf32(sp + 0x10, fr9);

        fr9 = rdf32(p + 0x30);
        fr10 = rdf32(sp);
        fr7 = rdf32(sp + 0x10);
        fr8 = rdf32(p + 0x34);
        fr6 = rdf32(sp + 0x14);
        fr5 = rdf32(p + 0x38);
        fr4 = rdf32(sp + 0x18);
        fr0 = fr10;
        fr8 = fr0 * fr6 + fr8;
        fr5 = fr0 * fr4 + fr5;
        fr9 = fr0 * fr7 + fr9;
        wrf32(sp + 0x18, fr5);
        wrf32(sp + 0x14, fr8);
        wrf32(sp + 0x10, fr9);

        fr4 = rdf32(sp);
        a.fr[0] = fr4;
        a.r[0] = sp + 0x10;
        a.r[1] = p + 0x24;
        a.r[2] = sp + 0x10;
        fill_stack_args(&a, sp);
        (void)tc_call(0x8c042362, &a);

        a.r[0] = sp + 0x04;
        a.r[1] = sp + 0x10;
        a.r[2] = sp + 0x1c;
        fill_stack_args(&a, sp);
        (void)tc_call(0x8c042324, &a);

        a.r[0] = sp + 0x04;
        fill_stack_args(&a, sp);
        fr0 = tc_callf(0x8c0612e4, &a);

        fr0 = sh4_fsqrt_rm(fr0);
        fr3 = rdf32(p + 0x0c);
        fr4 = fr0;
        fr3 = fr3 + fr4;
        wrf32(p + 0x0c, fr3);
        t0 = rd32(sp + 0x14);
        t1 = rd32(sp + 0x10);
        wr32(sp + 0x1c, t1);
        wr32(sp + 0x20, t0);
        t1 = rd32(sp + 0x18);
        wr32(sp + 0x24, t1);
        fr2 = rdf32(sp);
        fr3 = rdf32(0x8c042914);
        fr2 = fr2 + fr3;
        wrf32(sp, fr2);
    }
}
