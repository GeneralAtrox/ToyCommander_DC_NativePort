#include "tc_rt.h"

u32 fn_8c047042(u32 param_1, u32 param_2, u32 param_3)
{
    /* r15 at entry (not an input; fixed stack top used by the harness). Frame base S = r15 - 0x44. */
    u32 r15 = 0x8cffe000u;
    u32 s = r15 - 0x44u;
    TcArgs args = {0};

    /* sts.l PR,@-r15: the return address is not available here, store 0. */
    wr32(r15 - 4u, 0u);
    /* mov.l r4,@r15 / r5,@(4,r15) / r6,@(8,r15) */
    wr32(s, param_1);
    wr32(s + 4u, param_2);
    wr32(s + 8u, param_3);

    /* bsr 0x8c046f24 with r4 = S+0xc, r5 = param_1, r6 = param_2, r7 = param_3 */
    args.r[0] = s + 0xcu;
    args.r[1] = param_1;
    args.r[2] = param_2;
    args.r[3] = param_3;
    (void)tc_call(0x8c046f24u, &args);

    /* mov.l @(0x3c,r15),r0 */
    return rd32(s + 0x3cu);
}
