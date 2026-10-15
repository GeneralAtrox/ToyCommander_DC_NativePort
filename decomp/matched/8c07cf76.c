#include "tc_rt.h"

void fn_8c07cf76(s32 param_1, u32 param_2, u32 param_3)
{
    u32 r13;
    u32 t0;
    u32 t1;
    u32 v;
    TcArgs a = {0};
    TcArgs b = {0};
    TcArgs c = {0};

    /* frame: 8c07cf76 pushes r13 and PR, then makes 8 bytes of locals */
    wr32(0x8cffe000u - 12u, param_2);   /* mov.l r5,@(0x4,r15) */
    wr32(0x8cffe000u - 16u, param_3);   /* mov.l r6,@r15 */

    r13 = (u32)param_1;                 /* mov r4,r13 */

    /* jsr @r3 -> 8c077098(r13, param_2) */
    a.r[0] = r13;
    a.r[1] = param_2;
    a.r[2] = param_3;
    a.r[3] = 0u;
    t0 = tc_call(0x8c077098u, &a);

    /* bsr 8c07ce9a(r13, r0, param_3) */
    b.r[0] = r13;
    b.r[1] = t0;
    b.r[2] = param_3;
    b.r[3] = 0u;
    t1 = tc_call(0x8c07ce9au, &b);

    if (t1 == 0u) {
        v = rd32(r13 + 0x60u);
        if ((v & 1u) != 0u) {
            /* jmp 8c05a6bc(r13, param_2, param_3): tail call */
            c.r[0] = r13;
            c.r[1] = param_2;
            c.r[2] = param_3;
            c.r[3] = 0u;
            (void)tc_call(0x8c05a6bcu, &c);
            return;
        }
    }
    return;
}
