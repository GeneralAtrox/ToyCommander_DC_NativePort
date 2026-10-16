#include "tc_rt.h"

s32 fn_8c08d48c(s32 param_1)
{
    u32 r14 = (u32)param_1;
    u32 target;
    TcArgs a = {0};
    TcArgs b = {0};

    /* mov.l r14,@-r15 ; sts.l PR,@-r15 */
    wr32(0x8cffdffcu, sh4_r(14));
    wr32(0x8cffdff8u, 0u);

    /* mov r4,r14 ; mov.l @(0x24,r14),r3 ; jsr @r3 (r4 = param_1) */
    target = rd32(r14 + 0x24u);
    a.r[0] = (u32)param_1;
    (void)tc_call(target, &a);

    /* jsr @r2 with r2 = 0x8c097452, r4 = r14 */
    b.r[0] = r14;
    (void)tc_call(0x8c097452u, &b);

    /* r1 = r14 + 0x1c4 ; r0 = 0x7dc ; mov.l r0,@r1 */
    wr32(r14 + 0x1c4u, 0x7dcu);

    /* lds.l @r15+,PR ; rts ; mov.l @r15+,r14 : r0 still holds 0x7dc */
    return 0x7dc;
}
