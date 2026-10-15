#include "tc_rt.h"

void fn_8c04bc1e(s32 param_2)
{
    u32 r13 = (u32)param_2;
    u32 sp = 0x8cffe000u - 16u; /* r15 after the prologue */
    u32 target;
    u32 w;
    u32 ret;
    u32 i;
    f32 fr0;

    wrf32(sp, 1.0f); /* fmov.s fr3,@r15 */

    {
        TcArgs a0 = {0};
        a0.r[0] = r13;
        if (tc_call(0x8c04bb78u, &a0) == 0) {
            return;
        }
    }

    target = rd32(r13 + 0x70u);
    if (target != 0) {
        wr32(sp - 4u, sp);           /* mov.l r2,@-r15 */
        w = rd16(r13 + 0x0au);
        wr32(sp - 8u, w);            /* mov.l r0,@-r15 */
        wr32(sp - 12u, r13 + 0x10u); /* mov.l r2,@-r15 */

        {
            TcArgs a1 = {0};
            a1.r[0] = rd32(r13 + 0x6cu);
            a1.r[1] = r13 + 0x30u;
            a1.r[2] = r13 + 0x24u;
            a1.r[3] = r13 + 0x0cu;
            for (i = 0; i < 8u; i++) {
                a1.s[i] = rd32(sp - 12u + 4u * i);
            }
            ret = tc_call(target, &a1);
        }
        wr32(sp + 4u, ret); /* mov.l r0,@(0x4,r15) */

        {
            TcArgs a2 = {0};
            a2.r[0] = 0x8c0fd58cu;
            (void)tc_callf(0x8c061498u, &a2);
        }

        if (ret == 0) {
            TcArgs a3 = {0};
            a3.r[0] = r13;
            tc_call(0x8c04b17au, &a3);
            return;
        }
    }

    if (rd32(r13 + 0x10u) != 0) {
        {
            TcArgs a4 = {0};
            a4.r[0] = r13 + 0x24u;
            a4.r[1] = r13 + 0x24u;
            tc_call(0x8c061bc8u, &a4);
        }
        {
            TcArgs a5 = {0};
            a5.r[0] = r13 + 0x30u;
            tc_call(0x8c063588u, &a5);
        }
        {
            TcArgs a6 = {0};
            tc_call(0x8c061bb4u, &a6);
        }
        {
            TcArgs a7 = {0};
            a7.r[0] = r13 + 0x3cu;
            tc_call(0x8c0635b8u, &a7);
        }
        {
            TcArgs a8 = {0};
            fr0 = tc_callf(0x8c0636c2u, &a8);
        }
        wrf32(r13 + 0x14u, fr0); /* fmov fr0,@(r0,r13) */
    }

    {
        TcArgs a9 = {0};
        a9.r[0] = r13;
        a9.fr[0] = rdf32(sp); /* fmov.s @r15,fr4 */
        tc_call(0x8c04b56au, &a9);
    }
}
