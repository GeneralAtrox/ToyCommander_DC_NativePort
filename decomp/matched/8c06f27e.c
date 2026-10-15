#include "tc_rt.h"

void fn_8c06f27e(u32 param_2, u32 param_3, u32 param_4, u32 param_5)
{
    TcArgs args;
    u32 sp;
    u32 r2;
    u32 r3;
    u32 r7;

    /* add #-0x8,r15 : r15 = 0x8cffe000 - 8 */
    sp = 0x8cffdff8u;
    /* mov.l r7,@r15 */
    wr32(sp, param_5);
    /* mov #0x5c,r0 ; mov.l r5,@(r0,r4) */
    wr32(param_2 + 0x5cu, param_3);
    /* mov.w 0x930,r0 ; mov.l r6,@(r0,r4) */
    wr32(param_2 + 0x930u, param_4);
    /* mov.l @r5,r7 ; mov.l @r6,r2 */
    r7 = rd32(param_3);
    r2 = rd32(param_4);
    /* cmp/hs r2,r7 ; bt/s ; delay slot: mov.l r2,@(0x4,r15) (always executed) */
    wr32(sp + 4u, r2);
    if (r7 >= r2) {
        /* LAB_8c06f2ac: mov.l @(0x4,r15),r3 */
        r3 = rd32(sp + 4u);
    } else {
        /* bra 0x8c06f2ae ; delay slot: mov r7,r3 */
        r3 = r7;
    }
    /* LAB_8c06f2ae: mov #0,r5 ; mov.l r3,@(0x38,r4) ; mov.l r3,@(0x3c,r4) */
    wr32(param_2 + 0x38u, r3);
    wr32(param_2 + 0x3cu, r3);
    /* mov.l @r15,r6 ; add #0x8,r15 ; control falls into 0x8c06f2b8 */
    args.r[0] = param_2;
    args.r[1] = 0u;
    args.r[2] = param_5;
    args.r[3] = r7;
    args.fr[0] = 0.0f;
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    args.s[0] = 0u;
    args.s[1] = 0u;
    args.s[2] = 0u;
    args.s[3] = 0u;
    args.s[4] = 0u;
    args.s[5] = 0u;
    args.s[6] = 0u;
    args.s[7] = 0u;
    args.rlo[0] = 0u;
    args.rlo[1] = 0u;
    args.rlo[2] = 0u;
    args.rlo[3] = 0u;
    (void)tc_call(0x8c06f2b8u, &args);
}
