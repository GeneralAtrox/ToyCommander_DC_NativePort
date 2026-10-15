#include "tc_rt.h"

void fn_8c07a0b0(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5, u32 param_6, u32 param_7, u32 param_8, u32 param_9, u32 param_10, u32 param_r4)
{
    /* Entry stack pointer. The stack parameters are read from guest memory at and above it. */
    const u32 sp = 0x8cffe000u;
    TcArgs args = {0};
    u32 ret;
    u32 r2;
    u32 r3;

    /* sts.l PR,@-r15 is not modelled: PR is not visible to C code. */
    /* add #-0xc,r15: r15 = sp - 16 */
    wr32(sp - 16u, param_1);            /* mov.l r5,@r15 */
    wr32(sp - 12u, param_2);            /* mov.l r6,@(4,r15) */
    wr32(sp - 8u, param_3);             /* mov.l r7,@(8,r15) */
    r3 = rd32(sp + 4u);                 /* mov.l @(0x14,r15),r3: entry stack word 1 */
    wr32(sp - 20u, r3);                 /* mov.l r3,@-r15: r15 = sp - 20 */
    r2 = rd32(sp - 8u);                 /* mov.l @(0xc,r15),r6 */
    args.r[2] = r2;                     /* r6 */
    args.r[3] = rd32(sp + 0u);          /* mov.l @(0x14,r15),r7: entry stack word 0 */
    args.r[1] = rd32(sp - 12u);         /* mov.l @(0x8,r15),r5 (delay slot of bsr) */
    args.r[0] = param_r4;               /* r4 is unchanged up to the call */
    args.s[0] = r3;                     /* @(0,r15) at the call = saved word from sp - 20 */
    ret = tc_call(0x8c07963cu, &args);  /* bsr 0x8c07963c */

    /* r4 = r0 (return value) from here on, as ret. */
    r2 = rd32(sp - 16u);                /* mov.l @(0x4,r15),r2 */
    wr32(ret + 0x1cu, r2);              /* mov.l r2,@(0x1c,r4) */
    r3 = rd32(sp + 8u);                 /* mov.l @(0x1c,r15),r3 */
    wr32(ret + 0x14u, r3);              /* mov.l r3,@(0x14,r4) */
    r2 = rd32(sp + 12u);                /* mov.l @(0x20,r15),r2 */
    wr32(ret + 0x20u, r2);              /* mov.l r2,@(0x20,r4) */
    r3 = 128u;                          /* mov.w 0x8c07a1c8,r3: literal = 0x80 */
    wr32(ret + 0x10u, r3);              /* mov.l r3,@(0x10,r4) */
    r3 = 0u;                            /* mov #0,r3 */
    r2 = rd32(sp + 16u);                /* mov.l @(0x24,r15),r2 */
    wr32(ret + 0x2cu, r2);              /* mov.l r2,@(0x2c,r4) */
    wr32(ret + 0x24u, r3);              /* mov.l r3,@(0x24,r4) */
    r2 = rd32(sp + 20u);                /* mov.l @(0x28,r15),r2 */
    wr32(ret + 0x38u, r2);              /* mov.l r2,@(0x38,r4) */
    wr32(ret + 0x40u, r2);              /* mov.l r2,@(r0,r4) with r0 = 0x40 */
    r3 = rd32(sp + 24u);                /* mov.l @(0x2c,r15),r3 (r0 = 0x44 here) */
    wr32(ret + 0x3cu, r3);              /* mov.l r3,@(0x3c,r4) */
    wr32(ret + 0x44u, r3);              /* mov.l r3,@(r0,r4) with r0 = 0x44 */

    /* add #0x10,r15; lds.l @r15+,PR; rts: the PR restore is not modelled. */

    (void)param_4;
    (void)param_5;
    (void)param_6;
    (void)param_7;
    (void)param_8;
    (void)param_9;
    (void)param_10;
}
