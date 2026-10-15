#include "tc_rt.h"

void fn_8c0771d0(u32 param_1, u32 param_r4, u32 param_r5)
{
    TcArgs a;
    u32 sp;
    u32 r0v;
    u32 r4;
    u32 r2;
    u32 r3;
    u32 i;

    /* sts.l PR,@-r15 ; add #-4,r15 */
    sp = 0x8cffe000u - 4u;
    sp = sp - 4u;

    /* bsr 0x8c077098 with delay slot mov.l r6,@r15 */
    wr32(sp, param_1);

    a.r[0] = param_r4;
    a.r[1] = param_r5;
    a.r[2] = param_1;
    a.r[3] = 0u;
    for (i = 0u; i < 8u; i++) {
        a.s[i] = rd32(sp + 4u * i);
    }
    for (i = 0u; i < 8u; i++) {
        a.fr[i] = 0.0f;
    }
    for (i = 0u; i < 4u; i++) {
        a.rlo[i] = 0u;
    }

    r0v = tc_call(0x8c077098u, &a);
    r4 = r0v;

    /* tst r4,r4 ; bt 0x8c0771e8 */
    if (r4 != 0u) {
        /* LAB_8c0771de */
        r3 = rd32(sp);
        r2 = rd32(r4 + 0x14u);
        r2 = r2 & ~r3;
        wr32(r4 + 0x14u, r2);
    }

    /* LAB_8c0771e8: add #4,r15 ; lds.l @r15+,PR ; rts */
    return;
}
