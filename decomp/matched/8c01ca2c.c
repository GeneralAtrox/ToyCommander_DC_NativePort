#include "tc_rt.h"

void fn_8c01ca2c(u32 param_1)
{
    TcArgs args = {0};
    u32 sp;
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r3;
    u32 target;
    u32 i;

    sp = 0x8cffe000u - 4u;                  /* add #-0x4,r15 */
    r2 = rd32(param_1);                     /* mov r4,r5; mov.l @r5,r2 (r5 = param_1) */
    r3 = 0xfffffffeu;                       /* mov #-0x2,r3 */
    r0 = 0xffffff5du;                       /* mov.w 0x8c01cb86,r0 (sign-extended literal) */
    r2 = r2 + 1u;                           /* add #0x1,r2 */
    r2 = r2 & r3;                           /* and r3,r2 */
    r1 = r2;                                /* mov r2,r1 */
    r3 = r1;                                /* mov r1,r3 */
    wr32(sp, r2);                           /* mov.l r2,@r15 */
    wr32(param_1, r2);                      /* mov.l r2,@r5 */
    r2 = (u32)(s32)(s16)rd16(r3);           /* mov.w @r3,r2 */
    wr16(sp, (u16)r2);                      /* mov.w r2,@r15 */
    r2 = 0x8c0a5614u;                       /* mov.l 0x8c01cb8c,r2 (global 8c0a5614) */
    r3 = rd32(param_1);                     /* mov.l @r5,r3 */
    r3 = r3 + 2u;                           /* add #0x2,r3 */
    wr32(param_1, r3);                      /* mov.l r3,@r5 */
    r1 = (u32)(s32)(s16)rd16(sp);           /* mov.w @r15,r1 */
    r0 = r0 + r1;                           /* add r1,r0 */
    wr32(sp, r1);                           /* mov.l r1,@r15 */
    r0 = r0 << 2;                           /* shll2 r0 */
    target = rd32(r2 + r0);                 /* mov.l @(r0,r2),r0 */

    /* jmp @r0: the delay slot add #0x4,r15 runs first, then the tail call */
    sp = sp + 4u;
    for (i = 0; i < 8; i++) {
        args.s[i] = rd32(sp + 4u * i);
    }
    args.r[0] = param_1;                    /* r4 */
    args.r[1] = param_1;                    /* r5 */
    tc_call(target, &args);
}
