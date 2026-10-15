#include "tc_rt.h"

u32 fn_8c067730(s32 param_1, u32 param_2, s32 param_3, u32 param_r5)
{
    TcArgs args = {0};
    u32 base;
    u32 r4;
    u32 r9;
    u32 r10;
    u32 r12;
    u32 r0;

    r9 = (u32)param_3;
    r12 = 0;
    base = (u32)param_1 * 0x5cu + 0x8c0ff0e4u;
    wr32(base + 0x54u, (u32)param_3);
    wr32(base + 0x50u, param_2);
    r4 = rd32(0x8c0a7590u);
    r10 = rd32(base);
    if (r4 != 0) {
        wr32(0x8c0a8920u, r4);
        wr32(0x8c0a7590u, 0);
    }

    args.r[0] = r10;
    args.r[1] = param_r5;
    args.r[2] = param_2;
    args.r[3] = (u32)param_3;

    r0 = tc_call(0x8c0b0ec6u, &args);
    if (r0 == 0) {
        if (r9 == 0) {
            do {
                r0 = tc_call(0x8c0b1018u, &args);
            } while (r0 != 0);
            if (rd32(base + 0x14u) == 0) {
                r12 = 1;
            }
        } else {
            r12 = 1;
        }
    }

    if (r9 == 0) {
        if (rd32(0x8c0a7590u) == 0) {
            if (rd32(0x8c0a8920u) != 0) {
                wr32(0x8c0a7590u, rd32(0x8c0a8920u));
                wr32(0x8c0a8920u, 0);
            }
        }
    }

    return r12;
}
