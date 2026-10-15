#include "tc_rt.h"

/* jsr through r3 = 0x8c04ffb8 with r4 = arg0. The callee takes no other argument. */
static u32 call_one(u32 target, u32 arg0)
{
    TcArgs args = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};

    args.r[0] = arg0;
    return tc_call(target, &args);
}

s32 fn_8c050ab4(s32 param_2)
{
    u32 r4 = (u32)param_2;
    u32 r3;
    u32 r2;
    u32 r12 = 0;
    u32 r13;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 t;

    if (r4 == 0) {
        return 0;
    }
    r13 = rd32(r4 + 0x38);
    if (r13 == 0) {
        return 0;
    }
    r3 = rd32(r13 + 0x5c);
    if (r3 == 0) {
        return 0;
    }
    r12 = call_one(0x8c04ffb8, rd32(r13 + 0x5c));
    r2 = rd32(r13 + 0x930);
    if (r2 != 0) {
        r4 = call_one(0x8c04ffb8, rd32(r13 + 0x930));
        fr3 = (f32)(s32)r12;
        if ((s32)r12 < 0) {
            fr2 = 4294967296.0f;
            fr3 = fr3 + fr2;
        }
        fr5 = rdf32(r13 + 0x934);
        fr2 = (f32)(s32)r4;
        if ((s32)r4 < 0) {
            fr1 = 4294967296.0f;
            fr2 = fr2 + fr1;
        }
        fr0 = fr5;
        fr1 = 1.0f;
        fr0 = -fr0;
        fr0 = fr0 + fr1;
        fr2 = fr2 * fr0;
        fr0 = fr5;
        t = fr0 * fr3;
        fr2 = t + fr2;
        fr3 = rdf32(0x8c050bac);
        fr4 = fr2;
        if (fr2 > fr3) {
            fr3 = fr4;
            fr2 = rdf32(0x8c050bb0);
            fr3 = fr3 + fr2;
        } else {
            fr3 = fr4;
        }
        r12 = (u32)sh4_ftrc(fr3);
    }
    return (s32)r12;
}
