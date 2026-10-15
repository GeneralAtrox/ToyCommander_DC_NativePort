#include "tc_rt.h"

void fn_8c05cc8c(u32 param_1, s32 param_2)
{
    u32 sp = 0x8cffe000u - 40u;          /* r15 after the prologue: base of the 16-byte local */
    u32 p = param_1;                     /* r12: u16 pair pointer */
    s32 n = param_2;                     /* r11: loop count */
    u32 out = rd32(0x8c0fcfe0u);         /* r13: output pointer */

    while (n > 0) {
        u32 p1 = rd16(p + 2u);           /* mov.w @(0x2,r12),r0 ; extu.w */
        u32 p0 = rd16(p);                /* mov.w @r12,r5 ; extu.w */
        u32 a = rd32(0x8c0fc394u) + p1 * 12u;   /* r6 */
        u32 b = rd32(0x8c0fc38cu) + p0 * 12u;   /* r5 */
        u32 fn = rd32(0x8c0fc3e8u);      /* r3: indirect jsr target */

        TcArgs args = {0};
        args.r[0] = sp;
        args.r[1] = b;
        args.r[2] = a;
        tc_call(fn, &args);

        TcArgs args2 = {0};
        args2.r[0] = sp;
        u32 res = tc_call(0x8c055038u, &args2);

        res = res | rd32(0x8c0fc3b4u);   /* mov.l @r10,r2 ; or r2,r0 */
        wr32(out, res);
        out = out + 4u;

        p = p + 4u;
        n = n - 1;
    }

    wr32(0x8c0fcfe0u, out);
}
