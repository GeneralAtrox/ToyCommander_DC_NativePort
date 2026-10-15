#include "tc_rt.h"

void fn_8c0228a0(u32 param_r4, s32 param_r5, s32 param_r6, u32 param_r7, u32 param_6, f32 param_fr4, f32 param_fr5)
{
    TcArgs args = { { 0 }, { 0 } };
    u32 idx;
    u32 rec;
    u32 ptr;
    f32 fr4;

    idx = rd32(0x8c0a5a8cu);
    if ((s32)idx >= 0x10) {
        return;
    }
    rec = 0x8c0c7fccu + idx * 0x3cu;

    args.r[0] = rec;
    args.r[1] = param_r4;
    args.r[2] = (u32)param_r6;
    args.r[3] = param_r7;
    args.fr[0] = param_fr4;
    args.fr[1] = param_fr5;
    if (tc_call(0x8c022634u, &args) == 0) {
        return;
    }

    ptr = rd32(rec + 0x10);
    if (ptr != 0) {
        fr4 = rdf32(ptr + 0x28);
    } else {
        fr4 = 0.0f;
    }
    wrf32(rec + 0x1c, fr4);

    ptr = rd32(rec + 0x10);
    if (ptr != 0) {
        fr4 = rdf32(ptr + 0x2c);
    } else {
        fr4 = 0.0f;
    }
    wrf32(rec + 0x20, fr4);

    wrf32(rec + 0x14, (f32)param_r5);
    wrf32(rec + 0x18, (f32)param_r6);
    wrf32(rec + 0x24, param_fr4);
    wrf32(rec + 0x28, param_fr5);
    wr32(rec + 0x2c, 0xffffffffu);
    wr32(rec + 0x34, 0xffffffffu);
    wr32(rec + 0x30, param_r7);
    wr32(rec + 0x38, param_6);
    wr32(0x8c0a5aa8u, 1u);
    wr32(0x8c0a5aa4u, rd32(0x8c0a5a8cu));
    wr32(0x8c0a5a8cu, rd32(0x8c0a5a8cu) + 1u);
}
