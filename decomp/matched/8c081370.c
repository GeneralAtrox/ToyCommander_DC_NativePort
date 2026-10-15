#include "tc_rt.h"

u32 fn_8c081370(u32 param_1)
{
    TcArgs a = {0};
    u32 r12;
    u32 r13;
    u32 r4;
    u32 r5;
    u32 r1;

    /* mov.l r4,@r15 : param_1 saved at the frame slot 0x8cffdff0 */
    wr32(0x8cffdff0u, param_1);

    /* mov.l @(global 0x8c0fd7c0), r12 ; tst r12,r12 ; bt -> skip jsr */
    r12 = rd32(0x8c0fd7c0u);
    if (r12 != 0u) {
        a.r[0] = param_1;
        (void)tc_call(r12, &a);
    }

    /* jsr @0x8c066ada, no arguments */
    a.r[0] = param_1;
    (void)tc_call(0x8c066ada, &a);

    r4 = 3u;
    r13 = 0x8c0fd858u;
    for (;;) {
        r5 = rd32(r13 + 0x28u);
        if (r5 != 0u && (r5 & 0x80000000u) == 0u) {
            r1 = rd32(r13 + 4u);
            if ((r1 & param_1) != 0u) {
                a.r[0] = r4;
                a.r[1] = r5;
                (void)tc_call(0x8c066ada, &a);
                return 1u;
            }
        }
        r4 = r4 - 1u;
        r13 = r13 - 0x30u;
        if ((s32)r4 < 0) {
            break;
        }
    }
    return 0u;
}
