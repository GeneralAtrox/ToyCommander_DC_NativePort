#include "tc_rt.h"

void fn_8c02abfc(u32 param_r4, u32 param_r5, s32 param_r6, u32 param_r7, u32 param_7, f32 param_fr4, f32 param_fr5, f32 param_fr6)
{
    TcArgs args = {{0, 0, 0, 0}, {0.0f}};
    u32 g1;
    u32 r12;
    u32 p;

    g1 = rd32(0x8c0a61a4);
    r12 = rd32(0x8c0a5a64);
    if (g1 == (u32)param_r6) {
        p = r12;
        if (p == 0) {
            p = 0x8c0fc35c;
        }
        wr32(p + 0xc, param_r5);
        args.fr[0] = rdf32(0x8c02acb8);
        args.fr[1] = 0.0f;
        args.fr[2] = 0.0f;
        args.r[0] = rd32(0x8c0a5a64);
        args.r[1] = param_r5;
        args.r[2] = (u32)param_r6;
        args.r[3] = param_r7;
        (void)tc_call(0x8c052568, &args);
    } else {
        args.r[0] = r12;
        args.r[1] = param_r4;
        args.r[2] = (u32)param_r6;
        args.r[3] = param_r7;
        (void)tc_call(0x8c0286ee, &args);
        args.fr[0] = 1.0f;
        args.fr[1] = 0.0f;
        args.fr[2] = 0.0f;
        args.r[0] = rd32(0x8c0a5a64);
        (void)tc_call(0x8c052568, &args);
    }

    args.r[0] = 0;
    args.r[1] = param_r7;
    args.r[2] = param_7;
    args.r[3] = param_r7;
    args.fr[0] = param_fr4;
    args.fr[1] = param_fr5;
    args.fr[2] = param_fr6;
    (void)tc_call(0x8c052c78, &args);
    return;
}
