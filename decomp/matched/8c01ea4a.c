#include "tc_rt.h"

void fn_8c01ea4a(s32 param_r4, s32 param_r5)
{
    u32 frame = 0x8cffdfe8u; /* r15 after the prologue: 0x8cffe000 - 0x18 */
    u32 r13 = (u32)param_r4;
    u32 r12;
    u32 r3;
    u32 r6;
    f32 f4;
    f32 f5;
    f32 f6;
    f32 f7;
    f32 f8;
    f32 f9;
    TcArgs args = {{0}, {0}, {0}, {0}};

    /* r12 = (r5 != 0) */
    r12 = (param_r5 != 0) ? 1u : 0u;
    r3 = rd32(r13 + 0x34);
    if (r3 == 0) {
        return;
    }
    if (r12 == (u32)(rd8(r13 + 0x30) & 1)) {
        return;
    }

    r6 = rd32(r13 + 0x34) + 0xc;
    args.r[0] = frame;
    args.r[1] = r13;
    args.r[2] = r6;
    tc_call(0x8c062d38u, &args);

    if (r12 == 0) {
        f9 = rdf32(frame);
        f7 = rdf32(r13 + 0x24);
        f8 = rdf32(frame + 4);
        f6 = rdf32(r13 + 0x28);
        f7 = f7 - f9;
        f4 = rdf32(frame + 8);
        f5 = rdf32(r13 + 0x2c);
        f6 = f6 - f8;
        f5 = f5 - f4;
        wrf32(r13 + 0x2c, f5);
        wrf32(r13 + 0x28, f6);
        wrf32(r13 + 0x24, f7);
    } else {
        f9 = rdf32(frame);
        f5 = rdf32(r13 + 0x24);
        f8 = rdf32(frame + 4);
        f6 = rdf32(r13 + 0x28);
        f5 = f5 + f9;
        f4 = rdf32(frame + 8);
        f7 = rdf32(r13 + 0x2c);
        f6 = f6 + f8;
        f7 = f7 + f4;
        wrf32(r13 + 0x2c, f7);
        wrf32(r13 + 0x28, f6);
        wrf32(r13 + 0x24, f5);
    }

    /* r0 = r12, r1 = 0x1f01, r2 = r13 + 0x30, r3 = 0x8c067c2c */
    args.r[0] = r13 + 0x28;
    args.r[1] = frame + 8;
    args.r[2] = r13 + 0x24;
    args.r[3] = 0;
    args.rlo[0] = r12;
    args.rlo[1] = 0x1f01u;
    args.rlo[2] = r13 + 0x30;
    args.rlo[3] = 0x8c067c2cu;
    tc_call(0x8c067c2cu, &args);
}
