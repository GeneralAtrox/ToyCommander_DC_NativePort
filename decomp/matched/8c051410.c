#include "tc_rt.h"

void fn_8c051410(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5, u32 param_6, u32 param_7, u32 param_8, u32 param_9)
{
    /* r15 is 0x8cffe000 at entry. The prologue pushes r13, r12 and PR (12 bytes), then add #-0x64
       reserves 100 more, so sp is the frame base. The float parameters are kept as their raw bits,
       since every fmov in this function is a 32-bit copy. */
    u32 sp = 0x8cffe000u - 0x70u;
    TcArgs args = {0};

    wr32(sp + 0x14, param_1);
    wr32(sp + 0x1c, param_2);
    wr32(sp + 0x20, param_3);
    wr32(sp + 0x3c, param_4);
    wr32(sp + 0x50, param_6);
    wr32(sp + 0x48, param_7);
    wr32(sp + 0x44, param_8);
    wr32(sp + 0x4c, param_9);
    wr32(sp + 0x00, param_5); /* delay slot of jsr @r3 */

    args.r[0] = 0x8c0fc4ecu;
    args.r[1] = param_7;
    args.r[2] = param_8;
    args.r[3] = param_9;
    tc_call(0x8c0553fcu, &args);

    wr32(sp + 0x10, param_5);
    wr32(sp + 0x0c, param_2);
    wr32(sp + 0x40, param_1);
    wr32(sp + 0x54, 0);
    wr32(sp + 0x58, param_1);
    wr32(sp + 0x5c, param_2);
    wr32(sp + 0x60, param_5);

    args.r[0] = sp + 0x54;
    args.r[1] = param_6;
    args.r[2] = 0xe0000000u;
    args.r[3] = param_9;
    tc_call(0x8c058360u, &args);

    wr32(sp + 0x24, param_5);
    wr32(sp + 0x28, param_2);
    wr32(sp + 0x2c, param_3);
    wr32(sp + 0x54, 0);
    wr32(sp + 0x58, param_3);
    wr32(sp + 0x5c, param_2);
    wr32(sp + 0x60, param_5);

    args.r[0] = sp + 0x54;
    args.r[1] = param_7;
    args.r[2] = 0xe0000000u;
    args.r[3] = param_9;
    tc_call(0x8c058360u, &args);

    wr32(sp + 0x38, param_5);
    wr32(sp + 0x34, param_4);
    wr32(sp + 0x30, param_1);
    wr32(sp + 0x54, 0);
    wr32(sp + 0x58, param_1);
    wr32(sp + 0x5c, param_4);
    wr32(sp + 0x60, param_5);

    args.r[0] = sp + 0x54;
    args.r[1] = param_9;
    args.r[2] = 0xe0000000u;
    args.r[3] = param_9;
    tc_call(0x8c058360u, &args);

    wr32(sp + 0x18, param_5);
    wr32(sp + 0x04, param_4);
    wr32(sp + 0x08, param_3);
    wr32(sp + 0x54, 0);
    wr32(sp + 0x58, param_3);
    wr32(sp + 0x5c, param_4);
    wr32(sp + 0x60, param_5);

    args.r[0] = sp + 0x54;
    args.r[1] = param_8;
    args.r[2] = 0xf0000000u;
    args.r[3] = param_9;
    tc_call(0x8c058360u, &args);
}
