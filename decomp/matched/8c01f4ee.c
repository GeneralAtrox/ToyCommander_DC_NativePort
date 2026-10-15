#include "tc_rt.h"

f32 fn_8c01f4ee(s32 param_r4)
{
    /* Guest address of the local frame: the original's r15 after the prologue. */
    u32 frame = 0x8cffdfecu;
    u32 r4 = (u32)param_r4;
    u32 off;
    u32 base;
    u32 q;
    u32 v;
    u32 o;
    s32 level;
    TcArgs args;

    if (r4 == 0u) {
        return 0.0f;
    }
    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }
    off = (r4 - 1u) << 2;
    base = rd32(rd32(0x8c0c78a0u) + 456u);
    q = rd32(base + off);
    v = rd32(q + 0x108u);
    o = rd32(q + 0x100u);
    level = (s32)rd32(o);
    if (level < 2) {
        return 0.0f;
    }
    if (level < 5) {
        return rdf32(v + 0x2cu);
    }
    wr32(frame, v);
    args.r[0] = frame + 4u;
    args.r[1] = v;
    args.r[2] = 0u;
    args.r[3] = 0u;
    args.fr[0] = 0.0f;
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    (void)tc_call(0x8c01ead8u, &args);
    return rdf32(frame + 0xcu);
}
