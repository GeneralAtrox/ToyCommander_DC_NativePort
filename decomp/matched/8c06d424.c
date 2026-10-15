#include "tc_rt.h"

void fn_8c06d424(s32 param_1)
{
    u32 sp = 0x8cffe000u;
    u32 r13 = (u32)param_1;
    u32 r4;
    u32 ret;
    u32 v;
    u32 old588;
    u32 old580;
    u32 t;
    TcArgs a = {0};

    /* mov.l r13,@-r15 */
    wr32(sp - 4u, r13);

    /* mov.w #0x238,r0 ; mov.b @(r0,r13),r4  (sign-extended byte) */
    r4 = (u32)rd8(r13 + 568u);
    if ((r4 & 0x80u) != 0u) {
        r4 |= 0xffffff00u;
    }

    /* jsr @r3 : 0x8c068418(r4, r5 = r15) */
    a.r[0] = r4;
    a.r[1] = sp - 12u;
    ret = tc_call(0x8c068418u, &a);

    /* tst r0,r0 ; bt -> end */
    if (ret != 0u) {
        v = rd32(sp - 12u);
        old588 = rd32(r13 + 588u);
        wr32(r13 + 588u, v);
        t = (v - old588) & 0xffffu;
        old580 = rd32(r13 + 580u);
        wr32(r13 + 580u, old580 + t);
    }
}
