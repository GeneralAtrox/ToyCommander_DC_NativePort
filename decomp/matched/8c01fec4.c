#include "tc_rt.h"

void fn_8c01fec4(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5, u32 param_6)
{
    /* sp is r15 after the prologue: local[0] at sp, param_5 at sp+0x10, param_6 at sp+0x14. */
    u32 sp = 0x8cffdff0u;
    u32 t;
    u32 t2;
    TcArgs args = { { 0u }, { 0.0f } };

    wr32(sp, param_4);                          /* mov.l r7,@r15 */
    if (param_2 == 0xffffffffu) {               /* cmp/eq #-1,r0; bt/s */
        return;
    }

    t = rd32(param_1);                          /* LAB_8c01fed8 */
    wr32(param_1, t | 1u);
    wr32(param_1 + 8u, param_2);
    wr32(param_1 + 12u, param_3);
    wr32(param_1 + 24u, param_6);
    if (param_4 == param_5) {                   /* cmp/eq r2,r1; bt */
        return;
    }

    args.r[0] = sp;                             /* LAB_8c01fef2: r4 = r15, r5 = r15+0x10 */
    args.r[1] = sp + 0x10u;
    args.r[2] = param_3;
    args.r[3] = param_4;
    (void)tc_call(0x8c04f6f0u, &args);          /* jsr @r2 */

    t = 0u - rd32(sp);                          /* neg r3 ; mov.l r3,@r15 */
    wr32(sp, t);
    t = t & 0xffffu;                            /* extu.w r3,r3 */
    t2 = 0u - rd32(sp + 0x10u);                 /* neg r2 ; mov.l r2,@(0x10,r15) */
    wr32(sp + 0x10u, t2);
    t2 = t2 & 0xffffu;                          /* extu.w r2,r2 */
    wr32(sp, t);                                /* mov.l r3,@r15 */
    wr32(sp + 0x10u, t2);                       /* mov.l r2,@(0x10,r15) */

    t = rd32(sp);
    if ((s32)t > (s32)32768) {                  /* cmp/gt r3,r1; bf */
        t = t - 0x10000u;
        wr32(sp, t);
    }

    wr32(param_1, rd32(param_1) | 0x20u);       /* LAB_8c01ff20 */
    wr32(param_1 + 16u, rd32(sp));
    wr32(param_1 + 20u, rd32(sp + 0x10u));
}
