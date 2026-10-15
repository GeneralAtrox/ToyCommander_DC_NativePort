#include "tc_rt.h"

/* jsr 0x8c058360 with r4, r5, r6 set; it takes no stack arguments. */
static u32 call_8c058360(u32 r4v, u32 r5v, u32 r6v)
{
    TcArgs a = { { r4v, r5v, r6v, 0u }, { 0 }, { 0 } };
    return tc_call(0x8c058360u, &a);
}

void fn_8c0512d0(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5)
{
    /* r15 in the body: entry 0x8cffe000, minus 5 saved registers (0x14), minus the 0x50 frame. */
    u32 sp = 0x8cffdf9cu;
    u32 g;

    /* 8c0512dc..8c0512f8: spill the FP parameters into the frame. */
    wr32(sp + 0x30, param_1);
    wr32(sp + 0x38, param_2);
    wr32(sp + 0x28, param_3);
    wr32(sp + 0x2c, param_4);

    /* 8c0512f0..8c051330: first call, struct at sp+0x40. */
    g = rd32(0x8c0a77a0u);
    wr32(sp + 0x1c, g);
    wr32(sp + 0x34, param_2);
    wr32(sp + 0x3c, param_1);
    wr32(sp + 0x40, 0u);
    wr32(sp + 0x44, param_1);
    wr32(sp + 0x48, param_2);
    wr32(sp + 0x4c, g);
    call_8c058360(sp + 0x40, param_5, 0xe0000000u);

    /* 8c051334..8c051370: second call. */
    g = rd32(0x8c0a77a0u);
    wr32(sp + 0x20, g);
    wr32(sp + 0x0c, param_2);
    wr32(sp + 0x10, param_3);
    wr32(sp + 0x40, 0u);
    wr32(sp + 0x44, param_3);
    wr32(sp + 0x48, param_2);
    wr32(sp + 0x4c, g);
    call_8c058360(sp + 0x40, param_5, 0xe0000000u);

    /* 8c051374..8c0513aa: third call. */
    g = rd32(0x8c0a77a0u);
    wr32(sp + 0x04, g);
    wr32(sp + 0x18, param_4);
    wr32(sp + 0x00, param_1);
    wr32(sp + 0x40, 0u);
    wr32(sp + 0x44, param_1);
    wr32(sp + 0x48, param_4);
    wr32(sp + 0x4c, g);
    call_8c058360(sp + 0x40, param_5, 0xe0000000u);

    /* 8c0513b0..8c0513ec: fourth call, r6 = 0xf0000000. */
    g = rd32(0x8c0a77a0u);
    wr32(sp + 0x24, g);
    wr32(sp + 0x08, param_4);
    wr32(sp + 0x14, param_3);
    wr32(sp + 0x40, 0u);
    wr32(sp + 0x44, param_3);
    wr32(sp + 0x48, param_4);
    wr32(sp + 0x4c, g);
    call_8c058360(sp + 0x40, param_5, 0xf0000000u);
}
