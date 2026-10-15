#include "tc_rt.h"

void fn_8c076cfa(u32 param_1, s32 param_2, u32 param_r5)
{
    TcArgs a;
    u32 r5;
    u32 r4;

    /* stack frame: the original saves its arguments at r15-12 and r15-8 (r15 = 0x8cffe000 at entry) */
    wr32(0x8cffdff4u, param_1);
    wr32(0x8cffdff8u, (u32)param_2);

    /* call 0x8c0770b8(param_1, param_r5, 4096) */
    a.r[0] = param_1;
    a.r[1] = param_r5;
    a.r[2] = 4096u;
    a.r[3] = 0u;
    a.fr[0] = 0.0f;
    a.fr[1] = 0.0f;
    a.fr[2] = 0.0f;
    a.fr[3] = 0.0f;
    a.fr[4] = 0.0f;
    a.fr[5] = 0.0f;
    a.fr[6] = 0.0f;
    a.fr[7] = 0.0f;
    a.s[0] = 0u;
    a.s[1] = 0u;
    a.s[2] = 0u;
    a.s[3] = 0u;
    a.s[4] = 0u;
    a.s[5] = 0u;
    a.s[6] = 0u;
    a.s[7] = 0u;
    r5 = tc_call(0x8c0770b8u, &a);

    if (r5 != 0u) {
        r4 = rd32(r5 + 0x20u);
        if (r4 != 0u) {
            if (param_2 >= 0) {
                wr32(r4 + 0xcu, (u32)param_2);
            }
            /* tail call 0x8c076b72(param_1, r5) */
            a.r[0] = param_1;
            a.r[1] = r5;
            a.r[2] = 4096u;
            a.r[3] = 0u;
            (void)tc_call(0x8c076b72u, &a);
            return;
        }
    }
    return;
}
