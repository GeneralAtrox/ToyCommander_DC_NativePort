#include "tc_rt.h"

u32 fn_8c067a20(s32 param_1)
{
    u32 p = (u32)param_1;
    u32 g = 0x8c10e4c4u;
    u32 c = 0x8c10e550u;
    u32 q;
    s32 i;
    TcArgs args_x = {0};
    TcArgs args_y = {0};
    TcArgs args_z = {0};

    args_x.r[0] = g + 0x30u;
    args_x.r[1] = p;
    args_x.r[2] = 0x10u;
    tc_call(0x8c068370u, &args_x);

    args_y.rlo[0] = 0x8c10e544u;
    args_y.rlo[1] = p + 0x10u;
    tc_call(0x8c067e88u, &args_y);

    wr16(g + 0x40u, (u16)rd32(p + 0x1cu));
    if ((s32)(s16)rd16(g + 0x40u) < 2) {
        wr16(g + 0x42u, 0);
    }

    args_z.r[0] = g + 0x60u;
    args_z.r[1] = rd32(p + 0x24u);
    args_z.r[2] = 0x20u;
    tc_call(0x8c04efa8u, &args_z);

    i = 0;
    if ((s32)(s16)rd16(g + 0x40u) > 0) {
        do {
            wr32(c + (u32)i * 4u, rd32(p + 0x28u + (u32)i * 4u));
            i = i + 1;
        } while (i < (s32)(s16)rd16(g + 0x40u));
    }

    for (q = c + (u32)i * 4u; q < c + 0xcu; q = q + 4u) {
        wr32(q, 0);
    }

    return c;
}
