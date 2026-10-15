#include "tc_rt.h"

void fn_8c079824(s32 param_1, u32 param_2)
{
    u32 r13;
    u32 r0;
    u32 r2;
    TcArgs a1 = { {0u, 0u, 0u, 0u},
                  {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                  {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u},
                  {0u, 0u, 0u, 0u} };
    TcArgs a2 = { {0u, 0u, 0u, 0u},
                  {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                  {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u},
                  {0u, 0u, 0u, 0u} };

    r13 = (u32)param_1;

    /* mov.l r5,@r15 : saved argument at entry r15 - 12 */
    wr32(0x8cffdff4u, param_2);
    /* mov.l r5,@(0x20,r13) */
    wr32(r13 + 0x20u, param_2);

    r2 = rd32(r13 + 0x14u);
    if ((r2 & 0x00040000u) != 0u) {
        /* jsr 0x8c0566da with r4 = @(0x24,r13) */
        a1.r[0] = rd32(r13 + 0x24u);
        a1.r[1] = param_2;
        (void)tc_call(0x8c0566dau, &a1);

        /* jsr 0x8c05650e with r4 = @r15 (saved arg), r5 = 1 */
        a2.r[0] = rd32(0x8cffdff4u);
        a2.r[1] = 1u;
        r0 = tc_call(0x8c05650eu, &a2);

        /* mov.l r0,@(0x24,r13) (delay slot of bt/s, always executed) */
        wr32(r13 + 0x24u, r0);

        if (r0 == 0u) {
            /* 0x8c079858 */
            wr32(r13 + 0x20u, 0x8c0a27acu);
            r2 = rd32(r13 + 0x14u);
            r2 = r2 & 0xfffbffffu;
            wr32(r13 + 0x14u, r2);
        } else {
            /* 0x8c079850 */
            wr32(0x8c0fc454u, 0x8c07b304u);
        }
    }
}
