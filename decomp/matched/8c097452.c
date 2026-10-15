#include "tc_rt.h"

/* Calls a callee whose only compared argument register is r4. */
static u32 call_r4(u32 target, u32 arg0)
{
    TcArgs a;
    u32 i;

    for (i = 0; i < 4; i++) {
        a.r[i] = 0;
    }
    for (i = 0; i < 8; i++) {
        a.fr[i] = 0.0f;
        a.s[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        a.rlo[i] = 0;
    }
    a.r[0] = arg0;
    return tc_call(target, &a);
}

void fn_8c097452(u32 param_1)
{
    u32 r13;
    u32 v;

    r13 = 0;

    /* if (p[0x10] != 0) { call 8c06dd40(p[0x10]); p[0x10] = 0; } */
    v = rd32(param_1 + 0x10);
    if (v != 0) {
        (void)call_r4(0x8c06dd40u, v);
        wr32(param_1 + 0x10, r13);
    }

    /* call *(p + 0x40)(p) -- indirect call with r4 = p */
    v = rd32(param_1 + 0x40);
    (void)call_r4(v, param_1);

    /* if (p[0x14] != 0) { call 8c099298(p[0x14]); p[0x14] = 0; } */
    v = rd32(param_1 + 0x14);
    if (v != 0) {
        (void)call_r4(0x8c099298u, v);
        wr32(param_1 + 0x14, r13);
    }

    /* if (p[0x8] != 0) { call 8c099298(p[0x8]); p[0x8] = 0; } */
    v = rd32(param_1 + 0x8);
    if (v != 0) {
        (void)call_r4(0x8c099298u, v);
        wr32(param_1 + 0x8, r13);
    }

    /* if (p[0x4] != 0) { call 8c099044(p[0x4]); p[0x4] = 0; } */
    v = rd32(param_1 + 0x4);
    if (v != 0) {
        (void)call_r4(0x8c099044u, v);
        wr32(param_1 + 0x4, r13);
    }

    /* if (p[0] != 0) { call 8c0993d8(p[0]); p[0] = 0; } */
    v = rd32(param_1);
    if (v != 0) {
        (void)call_r4(0x8c0993d8u, v);
        wr32(param_1, r13);
    }
}
