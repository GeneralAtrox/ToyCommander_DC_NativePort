#include "tc_rt.h"

void fn_8c05db36(u32 param_1, u32 param_2, s32 param_3)
{
    /* Entry r15 is not visible through the API. The frame is sp0 - 0x28 after the prologue. */
    u32 sp0 = 0x8cffe000u;
    u32 frame = sp0 - 0x28u;
    u32 p = param_2;
    u32 q = (u32)param_3;
    TcArgs a;
    f32 fr4, fr5, fr6, fr7, fr8, fr9;

    /* Prologue: saved r13 and PR of the caller (their values are not visible through the API). */
    wr32(sp0 - 0x4u, 0u);
    wr32(sp0 - 0x8u, 0u);
    wr32(frame, param_1);

    fr9 = rdf32(q + 0x10u);
    fr6 = rdf32(p);
    fr8 = rdf32(q + 0x14u);
    fr7 = rdf32(p + 0x4u);
    fr5 = rdf32(q + 0x18u);
    fr4 = rdf32(p + 0x8u);
    fr8 = fr8 + fr7;
    fr9 = fr9 + fr6;
    fr5 = fr5 + fr4;
    wrf32(frame + 0x1cu, fr5);
    wrf32(frame + 0x18u, fr8);
    wrf32(frame + 0x14u, fr9);

    a.r[0] = frame + 0x8u;
    a.r[1] = q + 0x1cu;
    a.r[2] = p;
    a.r[3] = p + 0x8u;
    (void)tc_call(0x8c05d566u, &a);

    wr32(frame + 0x4u, q + 0x28u);
    a.fr[1] = rdf32(q + 0x2cu);
    a.fr[0] = rdf32(q + 0x28u);
    a.r[0] = rd32(frame);
    a.r[1] = frame + 0x14u;
    a.r[2] = frame + 0x8u;
    a.r[3] = 0u;
    (void)tc_call(0x8c07f1fcu, &a);
}
