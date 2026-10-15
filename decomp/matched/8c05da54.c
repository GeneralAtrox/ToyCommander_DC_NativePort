#include "tc_rt.h"

void fn_8c05da54(u32 param_1, u32 param_2, s32 param_3)
{
    /* sp is r15 after the prologue (184-byte frame). Entry pushes are not modelled. */
    u32 sp = 0x8cffdf3cu;
    u32 a = (u32)param_3;   /* r13 */
    u32 b = param_2;        /* r6 */
    u32 r0, r1, r2, r3;
    f32 fr4, fr5, fr6, fr7, fr8, fr9;
    TcArgs args = {0};

    wr32(sp, param_1);

    fr7 = rdf32(b);
    fr8 = rdf32(a + 0x10);
    fr6 = rdf32(b + 4);
    fr9 = rdf32(a + 0x14);
    fr4 = rdf32(b + 8);
    fr5 = rdf32(a + 0x18);
    fr9 = fr9 + fr6;
    fr8 = fr8 + fr7;
    fr5 = fr5 + fr4;
    wrf32(sp + 12, fr5);
    wrf32(sp + 8, fr9);
    wrf32(sp + 4, fr8);

    r2 = rd32(a + 0x34);
    r3 = rd32(a + 0x38);
    wr32(sp + 0x10, r2);
    wr32(sp + 0x14, r3);
    r2 = rd32(a + 0x3c);
    wr32(sp + 0x18, r2);

    fr6 = rdf32(a + 0x1c);
    fr5 = rdf32(a + 0x20);
    fr4 = rdf32(a + 0x24);
    fr6 = -fr6;
    fr5 = -fr5;
    fr4 = -fr4;
    wrf32(sp + 0x24, fr4);
    wrf32(sp + 0x20, fr5);
    wrf32(sp + 0x1c, fr6);

    fr6 = rdf32(a + 0x28);
    fr5 = rdf32(a + 0x2c);
    fr4 = rdf32(a + 0x30);
    fr6 = -fr6;
    fr5 = -fr5;
    fr4 = -fr4;
    wrf32(sp + 0x30, fr4);
    wrf32(sp + 0x2c, fr5);
    wrf32(sp + 0x28, fr6);

    r2 = rd32(a + 0x1c);
    r3 = rd32(a + 0x20);
    wr32(sp + 0x34, r2);
    wr32(sp + 0x38, r3);
    r2 = rd32(a + 0x24);
    wr32(sp + 0x3c, r2);
    r1 = rd32(a + 0x28);
    r0 = rd32(a + 0x2c);
    wr32(sp + 0x40, r1);
    wr32(sp + 0x44, r0);
    r1 = rd32(a + 0x30);
    wr32(sp + 0x48, r1);

    fr7 = rdf32(a + 0x34);
    fr5 = rdf32(a + 0x38);
    fr6 = rdf32(a + 0x3c);
    fr7 = -fr7;
    fr5 = -fr5;
    fr4 = -fr6;
    wrf32(sp + 0x54, fr4);
    wrf32(sp + 0x50, fr5);
    wrf32(sp + 0x4c, fr7);

    /* bsr 0x8c05d814: r4 = sp+0x58, r5 = a+0x1c, r6 = a+0x40, r7 = sp+4 */
    args.r[0] = sp + 0x58;
    args.r[1] = a + 0x1c;
    args.r[2] = a + 0x40;
    args.r[3] = sp + 4;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    args.fr[3] = fr7;
    args.fr[4] = fr8;
    args.fr[5] = fr9;
    tc_call(0x8c05d814u, &args);

    /* jsr @r3 (0x8c07f17c): r4 = [sp], r5 = sp+0x58, r6 = sp+0x10 */
    args.r[0] = rd32(sp);
    args.r[1] = sp + 0x58;
    args.r[2] = sp + 0x10;
    tc_call(0x8c07f17cu, &args);
}
