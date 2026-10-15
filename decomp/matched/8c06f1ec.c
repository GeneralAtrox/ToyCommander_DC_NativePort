#include "tc_rt.h"

void fn_8c06f1ec(u32 param_1, s32 param_2, s32 param_3, u32 param_r7)
{
    u32 r13;
    TcArgs a = {0};

    r13 = param_1;

    /* setup block (original order of memory writes) */
    wrf32(r13 + 0x934u, 1.0f);
    wrf32(r13 + 0x34u, 0.0f);
    wr32(r13 + 0x4cu, 0u);
    wr32(r13 + 0x00u, 0u);
    wr32(r13 + 0x40u, r13 + 0x60u);
    wr32(r13 + 0x44u, r13 + 0x350u);
    wr32(r13 + 0x48u, r13 + 0x640u);

    if (param_2 != 0 && param_3 != 0) {
        /* tail call: jmp/bra 0x8c06f27e with r4=r13, r5, r6, r7 unchanged */
        a.r[0] = r13;
        a.r[1] = (u32)param_2;
        a.r[2] = (u32)param_3;
        a.r[3] = param_r7;
        (void)tc_call(0x8c06f27eu, &a);
        return;
    }

    wr32(r13 + 0x38u, 0x1eu);
    wr32(r13 + 0x3cu, 0x1eu);
    wr32(rd32(r13 + 0x44u), 0u);
    wr32(rd32(r13 + 0x44u) + 4u, 0u);

    /* call 1: r4=0x1e, r5 = *(r13+0x40) + 8 */
    a.r[0] = 0x1eu;
    a.r[1] = rd32(r13 + 0x40u) + 8u;
    a.r[2] = (u32)param_3;
    a.r[3] = param_r7;
    (void)tc_call(0x8c050fe8u, &a);

    /* call 2: r4=0x1e, r5 = *(r13+0x44) + 8 */
    a.r[0] = 0x1eu;
    a.r[1] = rd32(r13 + 0x44u) + 8u;
    a.r[2] = (u32)param_3;
    a.r[3] = param_r7;
    (void)tc_call(0x8c050fe8u, &a);

    /* call 3: r4=0x1e, r5 = *(r13+0x48) + 8 */
    a.r[0] = 0x1eu;
    a.r[1] = rd32(r13 + 0x48u) + 8u;
    a.r[2] = (u32)param_3;
    a.r[3] = param_r7;
    (void)tc_call(0x8c050fe8u, &a);
}
