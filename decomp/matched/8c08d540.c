#include "tc_rt.h"

s32 fn_8c08d540(s32 param_1)
{
    u32 r14;
    u32 r2;
    TcArgs a = {{0}};

    r14 = (u32)param_1;

    r2 = rd32(r14 + 0x1c4);
    if (r2 != 0x7dc) {
        a.r[0] = r14;
        (void)tc_call(0x8c08d48c, &a);
    }

    a.r[0] = r14;
    (void)tc_call(0x8c09780a, &a);

    r2 = rd32(r14 + 0x38);
    a.r[0] = r14;
    (void)tc_call(r2, &a);

    a.r[0] = r14;
    (void)tc_call(0x8c098f66, &a);

    r2 = rd32(r14 + 0x88);
    if (r2 != 0) {
        a.r[0] = rd32(r14 + 0x88);
        (void)tc_call(0x8c04c1be, &a);
        wr32(r14 + 0x88, 0);
    }

    wr32(r14 + 0x1c4, 0x7dd);
    return 0x7dd; /* r0 at rts */
}
