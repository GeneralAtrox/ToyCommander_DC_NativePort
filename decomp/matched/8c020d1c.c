#include "tc_rt.h"

void fn_8c020d1c(s32 param_r4, f32 param_fr4)
{
    u32 r4;
    u32 table;
    u32 obj;
    u32 type;
    u32 r3;
    u32 r13;
    f32 fr4;
    f32 fr5;
    f32 fr3;
    TcArgs args = { { 0 }, { 0 } };

    r4 = (u32)param_r4;
    fr4 = param_fr4;

    if (r4 == 0u) {
        return;
    }
    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }

    table = rd32(rd32(0x8c0c78a0u) + 456u);
    r4 = rd32(table + ((r4 - 1u) << 2));
    obj = rd32(r4 + 256u);
    type = rd32(obj);

    if (type != 10u && type != 11u && type != 12u) {
        return;
    }

    fr5 = 1.0f;
    r13 = rd32(r4 + 268u);
    r3 = 372u + r13;
    if (fr4 > fr5) {
        fr4 = fr5;
    }

    fr5 = 1.0f;
    fr5 = -fr5;

    if (type == 10u) {
        if (fr5 > fr4) {
            fr4 = fr5;
        }
    } else if (type == 11u) {
        fr3 = 0.0f;
        if (fr3 > fr4) {
            fr4 = fr3;
        }
    } else {
        if (fr5 > fr4) {
            fr4 = fr5;
        }
    }

    wrf32(r13 + 360u, fr4);
    args.r[0] = r3;
    args.r[1] = rd32(r13 + 364u);
    args.fr[0] = fr4;
    tc_call(0x8c0147acu, &args);
    return;
}
