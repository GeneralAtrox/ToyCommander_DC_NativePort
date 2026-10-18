#include "tc_rt.h"

void fn_8c054adc(u32 param_r4, f32 param_fr4, f32 param_fr5, f32 param_fr6, f32 param_fr7)
{
    u32 sp_entry = 0x8cffe000u;
    u32 sp = sp_entry - 0x60u;
    u32 a = sp + 0x8u;
    u32 r3;
    u32 r9;
    u32 r13;
    TcArgs args = {0};
    f32 fr0;
    f32 fr2;
    f32 fr3;
    f32 fr4 = param_fr4;
    f32 fr5 = param_fr5;
    f32 fr6 = param_fr6;
    f32 fr7 = param_fr7;
    f32 prod;

    /* Saved registers (sts.l PR,@-r15 at sp_entry-24 is not written: no API exposes PR). */
    wr32(sp_entry - 4u, sh4_r(13));
    wr32(sp_entry - 8u, sh4_r(12));
    wr32(sp_entry - 12u, sh4_r(11));
    wr32(sp_entry - 16u, sh4_r(10));
    wr32(sp_entry - 20u, sh4_r(9));

    wrf32(a + 4u, fr4);
    wrf32(a + 8u, fr5);
    fr3 = rdf32(0x8c0a77a0u);
    wrf32(a + 12u, fr3);
    r13 = a + 0x10u;
    wrf32(a + 0x14u, fr6);
    wrf32(a + 0x18u, fr7);
    fr3 = rdf32(0x8c0a77a0u);
    wrf32(a + 0x1cu, fr3);
    wr32(sp, a + 0x20u);
    wr32(a + 0x20u, rd32(a));
    wr32(a + 0x24u, rd32(a + 4u));
    wr32(a + 0x28u, rd32(a + 8u));
    wr32(a + 0x2cu, rd32(a + 12u));
    wr32(sp + 4u, a + 0x30u);
    fr5 = 0.0f;
    wr32(a + 0x30u, rd32(r13));
    wr32(a + 0x34u, rd32(r13 + 4u));
    wr32(a + 0x38u, rd32(r13 + 8u));
    wr32(a + 0x3cu, rd32(r13 + 12u));

    fr4 = rdf32(r13 + 4u);
    fr3 = rdf32(a + 4u);
    fr6 = rdf32(a + 8u);
    fr4 = fr4 - fr3;
    fr3 = rdf32(r13 + 8u);
    fr6 = fr6 - fr3;
    fr3 = 0.0f;
    fr7 = rdf32(0x8c0a77f4u);
    if (fr4 == fr3) {
        if (fr6 == fr3) {
            return;
        }
        fr4 = fr5;
        fr5 = fr7;
    } else if (fr6 == fr3) {
        fr4 = fr7;
    } else {
        fr3 = fr4;
        fr3 = fr3 * fr4;
        fr0 = fr6;
        prod = fr0 * fr6;
        fr3 = fr3 + prod;
        fr5 = fr3;
        fr5 = sh4_fsrra(fr5);
        fr7 = fr7 * fr5;
        fr5 = fr6;
        fr5 = fr5 * fr7;
        fr4 = fr4 * fr7;
    }

    fr2 = rdf32(a + 4u);
    fr2 = fr2 - fr5;
    wrf32(a + 4u, fr2);
    fr3 = rdf32(a + 8u);
    fr3 = fr3 - fr4;
    wrf32(a + 8u, fr3);
    fr2 = rdf32(r13 + 4u);
    fr2 = fr2 - fr5;
    wrf32(r13 + 4u, fr2);
    fr3 = rdf32(r13 + 8u);
    fr3 = fr3 - fr4;
    wrf32(r13 + 8u, fr3);

    r3 = rd32(sp);
    fr3 = rdf32(r3 + 4u);
    fr3 = fr3 + fr5;
    wrf32(r3 + 4u, fr3);
    r3 = rd32(sp);
    fr3 = rdf32(r3 + 8u);
    fr3 = fr3 + fr4;
    wrf32(r3 + 8u, fr3);
    r3 = rd32(sp + 4u);
    fr3 = rdf32(r3 + 4u);
    fr3 = fr3 + fr5;
    wrf32(r3 + 4u, fr3);
    r3 = rd32(sp + 4u);
    fr3 = rdf32(r3 + 8u);
    fr3 = fr3 + fr4;
    wrf32(r3 + 8u, fr3);

    r9 = a + 0x40u;
    r13 = a;
    do {
        /* r14 is runtime state: tc_call applies the callee's advance, so it is never cached here. */
        args.r[0] = r13;
        args.r[1] = param_r4;
        args.r[2] = 0xe0000000u;
        tc_call(0x8c058360u, &args);
        r13 = r13 + 0x10u;
        args.r[0] = r13;
        args.r[1] = param_r4;
        args.r[2] = 0xe0000000u;
        tc_call(0x8c058360u, &args);
        r13 = r13 + 0x10u;
    } while (r13 < r9);

    /* mov r14,r4; add #-0x20,r4; mov.l r3,@r4: r14 read live, after the calls. */
    wr32(sh4_r(14) - 0x20u, 0xf0000000u);
}
