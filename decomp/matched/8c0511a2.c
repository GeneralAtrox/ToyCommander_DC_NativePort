#include "tc_rt.h"

/* Calls 8c058360 with r4 = frame struct at sp+0x44, r5 = r5, r6 = r6.
 * s[0..7] are the frame words at sp+0..sp+0x1c at the call. */
static void call_8c058360(u32 sp, u32 r5, u32 r6)
{
    TcArgs a = {0};
    u32 k;

    a.r[0] = sp + 0x44u;
    a.r[1] = r5;
    a.r[2] = r6;
    for (k = 0u; k < 8u; k++) {
        a.s[k] = rd32(sp + 4u * k);
    }
    (void)tc_call(0x8c058360u, &a);
}

void fn_8c0511a2(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5, u32 param_6)
{
    /* r15 of the original frame (0x54 bytes), as the harness sets it. */
    u32 sp = 0x8cffdf9cu;

    /* prologue spills: fr4 -> +0x28, fr5 -> +0x30, fr6 -> +0x20, fr7 -> +0x2c, fr8 -> +0 and +0x34 */
    wr32(sp + 0x28u, param_1);
    wr32(sp + 0x30u, param_2);
    wr32(sp + 0x20u, param_3);
    wr32(sp + 0x2cu, param_4);
    wr32(sp + 0x00u, param_5);
    wr32(sp + 0x34u, param_5);
    wr32(sp + 0x40u, rd32(sp + 0x30u));
    wr32(sp + 0x38u, rd32(sp + 0x28u));

    /* struct at sp+0x44: {0.0f, p1, p2, p5} */
    wr32(sp + 0x44u, 0u);
    wr32(sp + 0x48u, rd32(sp + 0x38u));
    wr32(sp + 0x4cu, rd32(sp + 0x40u));
    wr32(sp + 0x50u, rd32(sp + 0x34u));

    /* call 1: r5 = param_6, r6 = 0xe0000000 */
    call_8c058360(sp, param_6, 0xe0000000u);

    wr32(sp + 0x3cu, rd32(sp + 0x00u));
    wr32(sp + 0x14u, rd32(sp + 0x30u));
    wr32(sp + 0x18u, rd32(sp + 0x20u));

    /* struct at sp+0x44: {0.0f, p3, p2, p5} */
    wr32(sp + 0x44u, 0u);
    wr32(sp + 0x48u, rd32(sp + 0x18u));
    wr32(sp + 0x4cu, rd32(sp + 0x14u));
    wr32(sp + 0x50u, rd32(sp + 0x3cu));

    /* call 2 */
    call_8c058360(sp, param_6, 0xe0000000u);

    wr32(sp + 0x1cu, rd32(sp + 0x00u));
    wr32(sp + 0x04u, rd32(sp + 0x2cu));
    wr32(sp + 0x08u, rd32(sp + 0x28u));

    /* struct at sp+0x44: {0.0f, p1, p4, p5} */
    wr32(sp + 0x44u, 0u);
    wr32(sp + 0x48u, rd32(sp + 0x08u));
    wr32(sp + 0x4cu, rd32(sp + 0x04u));
    wr32(sp + 0x50u, rd32(sp + 0x1cu));

    /* call 3 */
    call_8c058360(sp, param_6, 0xe0000000u);

    wr32(sp + 0x24u, rd32(sp + 0x00u));
    wr32(sp + 0x0cu, rd32(sp + 0x2cu));
    wr32(sp + 0x10u, rd32(sp + 0x20u));

    /* struct at sp+0x44: {0.0f, p3, p4, p5} */
    wr32(sp + 0x44u, 0u);
    wr32(sp + 0x48u, rd32(sp + 0x10u));
    wr32(sp + 0x4cu, rd32(sp + 0x0cu));
    wr32(sp + 0x50u, rd32(sp + 0x24u));

    /* call 4: r6 = 0xf0000000 */
    call_8c058360(sp, param_6, 0xf0000000u);
}
