#include "tc_rt.h"

void fn_8c05db96(u32 param_1, u32 param_2, s32 param_3)
{
    /* r15 after the prologue. The SH-4 stack pointer is not visible through tc_rt.h. */
    u32 frame = 0x8cffdf90u;
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};

    wr32(frame + 0x4u, param_1);
    wr32(frame + 0x8u, param_2);
    wr32(frame, (u32)param_3);

    /* bsr 0x8c05d7b8: r4 = frame+0xc, r5 = param_3+0x10, r6 = param_2 */
    args.r[0] = frame + 0xcu;
    args.r[1] = rd32(frame) + 0x10u;
    args.r[2] = rd32(frame + 0x8u);
    tc_call(0x8c05d7b8u, &args);

    /* jsr @r3 (0x8c07f17c): r4 = param_1, r5 = frame+0xc, r6 = param_3+0x70 */
    args.r[0] = rd32(frame + 0x4u);
    args.r[1] = frame + 0xcu;
    args.r[2] = rd32(frame) + 0x70u;
    tc_call(0x8c07f17cu, &args);
}
