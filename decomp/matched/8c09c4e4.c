#include "tc_rt.h"

u32 fn_8c09c4e4(s32 param_1)
{
    u32 r14 = (u32)param_1;
    TcArgs a = {{0}, {0}, {0}, {0}};

    /* mov.w #0x10b0,r0 ; mov.l @(r0,r14),r4 ; jsr @r13 (8c04c1be) */
    a.r[0] = rd32(r14 + 0x10b0u);
    (void)tc_call(0x8c04c1beu, &a);

    /* mov.w #0x10a0,r0 ; mov.l @(r0,r14),r4 ; jsr @r13 (8c04c1be) */
    a.r[0] = rd32(r14 + 0x10a0u);
    (void)tc_call(0x8c04c1beu, &a);

    /* mov r14,r4 ; jsr @r13 (8c04c1be) */
    a.r[0] = r14;
    (void)tc_call(0x8c04c1beu, &a);

    /* mov #0,r0 ; return */
    return 0u;
}
