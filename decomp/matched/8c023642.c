#include "tc_rt.h"

void fn_8c023642(s32 param_2, s32 param_3, s32 param_4)
{
    TcArgs a = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    u32 v;
    u32 c;
    u32 f;

    if (param_2 > 0) {
        a.r[0] = (u32)param_2;
        v = tc_call(0x8c040f38u, &a);

        a.r[0] = 0x8c0cbf24u;
        a.r[1] = 0x4cu;
        tc_call(0x8c04eed8u, &a);

        a.r[0] = 0x8c0cbf24u;
        a.fr[0] = 1.0f;
        tc_call(0x8c0622f6u, &a);

        wr32(0x8c0cbf24u + 0x30u, 2u);
        wr32(0x8c0cbf24u + 0x34u, v);
        wrf32(0x8c0cbf48u, 0.0f);
        wrf32(0x8c0cbf48u + 0x8u, 0.0f);
        wrf32(0x8c0cbf48u + 0x4u, 0.0f);

        if (param_3 > 0) {
            a.r[0] = (u32)param_3;
            c = tc_call(0x8c040faeu, &a);
            wr32(0x8c0cbf74u, c);

            a.r[0] = 0x8c0cbf24u;
            a.r[1] = 0x8c0cbf78u;
            a.r[2] = c;
            a.r[3] = rd32(0x8c0a76c4u);
            tc_call(0x8c0506fcu, &a);
        }

        if (param_4 > 0) {
            a.r[0] = (u32)param_4;
            f = tc_call(0x8c040faeu, &a);
            wr32(0x8c0cbf70u, f);
        }
    }
}
