#include "tc_rt.h"

u32 fn_8c09733a(u32 param_1, u32 param_2, s32 param_3)
{
    TcArgs a = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    TcArgs b = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    u32 t;
    u32 v;
    u32 r0;
    u32 scaled;
    u32 base;

    if (param_3 == 0) {
        /* 0x8c0b288e(param_1, param_2 >> 11 (arithmetic), 0) */
        a.r[0] = param_1;
        a.r[1] = (u32)(((s32)param_2) >> 11);
        a.r[2] = 0;
        (void)tc_call(0x8c0b288eu, &a);

        wr32(0x8c11546cu, 0);
        wr32(0x8c115470u, 0);

        if ((s32)param_2 >= 0) {
            v = param_2 & 0x7ffu;
        } else {
            t = (0u - param_2) & 0x7ffu;
            v = 0u - t;
        }
        wr32(0x8c0b0228u, v);
        return param_2;
    }

    if (param_3 == 1) {
        /* 0x8c097186(param_1, 0, param_2) */
        a.r[0] = param_1;
        a.r[1] = 0;
        a.r[2] = param_2;
        (void)tc_call(0x8c097186u, &a);

        /* 0x8c0b28da(param_1) */
        b.r[0] = param_1;
        r0 = tc_call(0x8c0b28dau, &b);

        r0 = r0 - 1u;
        scaled = r0 << 11;
        base = rd32(0x8c115470u);
        v = scaled + base;
        return v;
    }

    return 0xffffffffu;
}
