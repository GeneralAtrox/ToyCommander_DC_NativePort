#include "tc_rt.h"

void fn_8c08ed42(s32 param_1)
{
    u32 r14 = (u32)param_1;
    u32 v;
    TcArgs a;

    if (r14 == 0) {
        return;
    }

    /* LAB_8c08ed4c: if (*(r14+0x6c) != 0) { call 8c097180(*(r14+0x6c)); *(r14+0x6c) = 0; } */
    v = rd32(r14 + 0x6c);
    if (v != 0) {
        a.r[0] = v;
        a.r[1] = 0;
        a.r[2] = 0;
        a.r[3] = 0;
        (void)tc_call(0x8c097180u, &a);
        wr32(r14 + 0x6c, 0);
    }

    /* LAB_8c08ed60: if (*(r14+0xac) != 0) call 8c04c1be(*(r14+0xac)); */
    v = rd32(r14 + 0xac);
    if (v != 0) {
        a.r[0] = v;
        a.r[1] = 0;
        a.r[2] = 0;
        a.r[3] = 0;
        (void)tc_call(0x8c04c1beu, &a);
    }

    /* LAB_8c08ed6e: if (*(r14+0xb0) != 0) tail call 8c04c1be(*(r14+0xb0)); */
    v = rd32(r14 + 0xb0);
    if (v != 0) {
        a.r[0] = v;
        a.r[1] = 0;
        a.r[2] = 0;
        a.r[3] = 0;
        (void)tc_call(0x8c04c1beu, &a);
    }
}
