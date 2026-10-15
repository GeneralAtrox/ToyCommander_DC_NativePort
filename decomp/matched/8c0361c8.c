#include "tc_rt.h"

static f32 abs_f32(f32 x)
{
    return x < 0.0f ? -x : x;
}

void fn_8c0361c8(s32 param_2)
{
    u32 base = (u32)param_2;
    u32 r13;
    u32 r3;
    u32 off;
    f32 fr2;
    f32 fr3;
    TcArgs args = {0};

    if ((rd32(base + 0x64) & 0x80) == 0) {
        return;
    }
    r13 = rd32(base + 0x10c);
    r3 = rd32(r13 + 0x144);
    if (r3 != 0) {
        if ((rd32(base + 0x64) & 1) == 0 && rd32(r13 + 0x158) == 0) {
            wrf32(r13 + 0x15c, 0.0f);
            wrf32(r13 + 0x160, 0.0f);
        }
        return;
    }
    fr3 = rdf32(r13 + 0x17c);
    fr2 = rdf32(r13 + 0x168);
    fr3 = abs_f32(fr3);
    fr2 = abs_f32(fr2);
    if (fr2 > fr3) {
        off = 0x16c;
    } else {
        off = 0x170;
    }
    args.r[0] = r13 + 0x174;
    args.r[1] = rd32(r13 + off);
    args.fr[0] = rdf32(r13 + 0x168);
    tc_call(0x8c0147acu, &args);
}
