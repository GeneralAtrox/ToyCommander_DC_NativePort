#include "tc_rt.h"

void fn_8c0275da(u32 param_1)
{
    TcArgs args = {0};
    u32 sp = 0x8cffe000u; /* r15 at entry */
    u32 r0;
    u32 r13;
    u32 r3;

    /* mov.l r13,@-r15 / sts.l PR,@-r15: the caller's r13 and PR are not visible here, so these slots get 0 */
    wr32(sp - 4u, 0u);
    wr32(sp - 8u, 0u);
    /* add #-0x4,r15: r15 = sp - 12 */
    r13 = sp - 12u;

    r0 = rd32(param_1);
    if (r0 == 2u) {
        wr32(r13, 0xffff0000u);
    } else if (r0 == 3u) {
        wr32(r13, 0xff00ff00u);
    } else {
        wr32(r13, 0xffffff57u);
    }

    r3 = rd32(r13);
    /* mov.l r3,@-r15: stack argument s0, at sp - 16 */
    wr32(sp - 16u, r3);
    args.r[0] = param_1;
    args.s[0] = r3;
    (void)tc_call(0x8c04c06cu, &args);

    /* add #0x8,r15; lds.l @r15+,PR; mov.l @r15+,r13; rts: no further memory writes */
}
