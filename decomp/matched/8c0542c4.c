#include "tc_rt.h"

void fn_8c0542c4(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5, u32 param_6, u32 param_7, s32 param_8, u32 param_9, s32 param_10, u32 param_11, u32 param_12, u32 param_13, u32 param_14, u32 param_15, u32 param_16, u32 param_17)
{
    u32 base = (u32)param_8;
    u32 sp = 0x8cffe000u;
    u32 v0;
    u32 v1;
    u32 v2;
    u32 t;
    TcArgs args;

    /* fr4..fr10 are stored as their raw bits (fmov is a plain 32-bit move) */
    wr32(base + 0x74, param_9);
    wr32(base + 0xec, 0);
    if (param_10 == 0) {
        wr32(base + 0xf0, 0xffffffffu);
        wr32(base + 0x78, 0xffffffffu);
    } else {
        wr32(base + 0xf0, (u32)param_10);
        wr32(base + 0x78, (u32)param_10);
    }

    v0 = rd32(param_11);
    v1 = rd32(param_11 + 4);
    wr32(base + 0x7c, v0);
    wr32(base + 0x80, v1);
    v2 = rd32(param_11 + 8);
    wr32(base + 0x84, v2);
    wr32(base + 0x94, param_1);

    v0 = rd32(param_12);
    v1 = rd32(param_12 + 4);
    wr32(base + 0x98, v0);
    wr32(base + 0x9c, v1);
    v2 = rd32(param_12 + 8);
    wr32(base + 0xa0, v2);
    wr32(base + 0xb0, param_2);

    v0 = rd32(param_11);
    v1 = rd32(param_11 + 4);
    wr32(base + 0xf4, v0);
    wr32(base + 0xf8, v1);
    v2 = rd32(param_11 + 8);
    wr32(base + 0xfc, v2);
    wr32(base + 0xb4, param_13);
    wr32(base + 0xbc, param_3);

    wr32(base + 0xc0, param_14);
    wr32(base + 0xc8, param_4);
    wr32(base + 0xcc, param_15);
    wr32(base + 0xd4, param_5);
    wr32(base + 0xd8, param_16);
    wr32(base + 0xe0, param_6);
    wr32(base + 0xe4, param_17);
    wr32(base + 0xe8, param_7);

    t = rd32(base + 0x74);
    if ((t & 1) == 0) {
        return;
    }

    /* the original pushes r13 and PR here; their entry values are not runtime state */
    wr32(sp - 4, 0);
    wr32(sp - 8, 0);
    t = rd32(base + 0x74);
    wr32(base + 0x74, t | 1);
    t = rd32(base + 0x78);
    wr32(base + 0xf0, t);

    args.r[0] = base;
    args.r[1] = param_9;
    args.r[2] = (u32)param_10;
    args.r[3] = param_11;
    args.fr[0] = 0.0f;
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    args.s[0] = 0;
    args.s[1] = 0;
    args.s[2] = 0;
    args.s[3] = 0;
    args.s[4] = 0;
    args.s[5] = 0;
    args.s[6] = 0;
    args.s[7] = 0;
    args.rlo[0] = 0;
    args.rlo[1] = 0;
    args.rlo[2] = 0;
    args.rlo[3] = 0;
    (void)tc_call(0x8c05438au, &args);

    t = rd32(0x8c0a76c4u);
    wr32(base + 0xec, t);
}
