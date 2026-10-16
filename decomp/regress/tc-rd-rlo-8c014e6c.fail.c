/* BROKEN CONTROL: the helper gets 0xb02 in r1 instead of 0xb01. */
#include "tc_rt.h"

void fn_8c014e6c(u32 param_1, s32 param_2, s32 param_3, u32 param_r7)
{
    TcArgs args = {0};
    u32 sp = 0x8cffe000u - 8u; /* r15 after sts.l PR,@-r15 and add #-4,r15 */
    u32 g = 0x8c0a782cu;       /* global 8c0a782c (literal at 8c014f38) */
    u8 b;
    u32 r0;
    u32 r1;
    u32 i;

    wr32(sp, param_1); /* mov.l r4,@r15 */

    /* copy 16 bytes of the global to *param_1 */
    r0 = rd32(g + 4);
    r1 = rd32(g);
    wr32(param_1, r1);
    wr32(param_1 + 4, r0);
    r0 = rd32(g + 0xc);
    r1 = rd32(g + 8);
    wr32(param_1 + 8, r1);
    wr32(param_1 + 0xc, r0);

    /* and #0xfb on *param_1 */
    wr8(param_1, (u8)(rd8(param_1) & 0xfb));

    args.r[0] = param_1;
    args.r[1] = (u32)param_2;
    args.r[2] = (u32)param_3;
    args.r[3] = param_r7;
    args.rlo[0] = param_r7;     /* r0 = r7 */
    args.rlo[1] = 0xb02u;       /* r1 = 0xb01 (mov.w literal) */
    args.rlo[2] = param_1 + 8;  /* r2 = r4 + 8 (delay slot of jsr) */
    args.rlo[3] = 0x8c067c2cu;  /* r3 = callee address */
    for (i = 0; i < 8; i++) {
        args.s[i] = rd32(sp + 4 * i);
    }
    tc_call(0x8c067c2cu, &args); /* jsr @r3 */

    /* bit 2 of byte 0xa: set if param_2 != 0, else clear */
    if (param_2 == 0) {
        b = (u8)(rd8(param_1 + 0xa) & 0xfb);
    } else {
        b = (u8)(rd8(param_1 + 0xa) | 0x4);
    }
    wr8(param_1 + 0xa, b); /* delay slot of bt/s: always executed */

    /* bit 1 of byte 0xa: set if param_3 != 0, else clear */
    if (param_3 == 0) {
        b = (u8)(rd8(param_1 + 0xa) & 0xfd);
    } else {
        b = (u8)(rd8(param_1 + 0xa) | 0x2);
    }
    wr8(param_1 + 0xa, b);

    /* byte 7: (b & 0xe7) | 8 */
    wr8(param_1 + 7, (u8)((rd8(param_1 + 7) & 0xe7) | 0x8));
}
