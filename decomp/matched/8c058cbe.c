#include "tc_rt.h"

/* Calls the guest function at target. r4..r7 are set as the original sets them,
 * and s[] holds the words at @(0..28,r15) of the frame at sp. Returns the callee's r0. */
static u32 call_guest(u32 target, u32 sp, u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs args = {0};
    u32 i;

    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    for (i = 0; i < 8; i++) {
        args.s[i] = rd32(sp + 4 * i);
    }
    return tc_call(target, &args);
}

u32 fn_8c058cbe(u32 param_1, u32 param_2, u32 param_3, u32 param_4, s32 param_5)
{
    /* r15 is 0x8cffe000 at entry. The pushes (r13, r12, r11, PR) and the 0x28 frame
     * are below it, so r15 after "add #-0x28,r15" is 0x8cffe000 - 0x38. */
    u32 sp = 0x8cffe000u - 0x38u;
    u32 ptr;
    u32 ret;
    u32 a;
    u32 b;

    wr32(sp, param_1);                          /* mov.l r4,@r15 */
    if (param_2 != 0) {                         /* tst r13,r13 ; bf/s */
        wr32(param_2, param_3);                 /* mov.l r11,@r13 */
        wr32(param_2 + 4, param_4);             /* mov.l r12,@(0x4,r13) */
        ptr = param_2;
    } else {
        ret = call_guest(0x8c05740c, sp, sp + 4, param_2, param_3, param_4);
        if (ret == 0) {
            return 0;
        }
        if (param_5 != 0) {
            wr32(sp + 0x8 + 0x4, 1);            /* mov.l r3,@(0x8,r13) */
        }
        a = rd32(sp + 4);                       /* mov.l @r13,r4 */
        wr32(sp + 4, (a >= param_3) ? param_3 : a);
        b = rd32(sp + 8);                       /* mov.l @(0x4,r13),r4 */
        wr32(sp + 8, (b >= param_4) ? param_4 : b);
        ptr = sp + 4;
    }
    return call_guest(0x8c0585fc, sp, rd32(sp), ptr, (u32)param_5, param_4);
}
