#include "tc_rt.h"

s32 fn_8c05671a(s32 param_1, u32 param_2, u32 param_3)
{
    u32 r12 = (u32)param_1;
    u32 r13 = param_2;
    u32 saved_g1;
    u32 l0;
    u32 val;

    /* 8c056728..8c056738: g1 = *0x8c0fce00 is read once up front, g0 = *0x8c0a786c is tested */
    saved_g1 = rd32(0x8c0fce00u);
    if (rd32(0x8c0a786cu) == 0) {
        /* 8c05673e..8c056756 */
        if (r12 != 0) {
            if (rd32(0x8c0a7788u) == 2) {
                TcArgs a = {{r12, 0u, 0u, 0u}, {0.0f}, {0u}, {0u}};
                tc_call(0x8c058d26u, &a);
            }
            {
                TcArgs b = {{r12, 0x28u, 0u, 0u}, {0.0f}, {0u}, {0u}};
                tc_call(0x8c04eed8u, &b);
            }
        }
    }

    /* 8c056758..8c05676a: if (*param_2 == 0) { g1 = 1; r13 = param_2[1]; } else g1 = 0; */
    if (rd32(r13) == 0) {
        wr32(0x8c0fce00u, 1u);
        r13 = rd32(r13 + 4u);
    } else {
        wr32(0x8c0fce00u, 0u);
    }

    /* 8c05676c..8c056778: l0 = param_1 ? *(param_1 + 0x38) : 0 */
    if (r12 != 0) {
        l0 = rd32(r12 + 0x38u);
    } else {
        l0 = 0;
    }

    /* 8c056780..8c056788: if (param_1 != 0 && g2 == 2) call 8c0589cc(param_1, r13, l0) */
    if (r12 != 0) {
        if (rd32(0x8c0a7788u) == 2) {
            TcArgs c = {{r12, r13, l0, 0u}, {0.0f}, {0u}, {0u}};
            tc_call(0x8c0589ccu, &c);
        }
    }

    /* 8c05678c..8c0567ac: g1 = saved_g1; if (param_3 != 0) *param_3 = (r12 && g2 == 2) ? *(param_1 + 0x1c) : 0 */
    wr32(0x8c0fce00u, saved_g1);
    if (param_3 != 0) {
        val = 0;
        if (r12 != 0) {
            if (rd32(0x8c0a7788u) == 2) {
                val = rd32(r12 + 0x1cu);
            }
        }
        wr32(param_3, val);
    }

    return param_1;
}
