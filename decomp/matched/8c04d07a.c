#include "tc_rt.h"

u32 fn_8c04d07a(u32 param_r4)
{
    TcArgs a = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    u32 r12;
    u32 r13;
    u32 rb;

    if (rd32(0x8c0dfa38) != 0) {
        a.r[0] = param_r4; a.r[1] = 0; a.r[2] = 0; a.r[3] = 0;
        return tc_call(0x8c04e52a, &a);
    }

    r12 = 0;
    a.r[0] = param_r4; a.r[1] = 0; a.r[2] = 0; a.r[3] = 0;
    r13 = tc_call(0x8c04cf18, &a);
    if (r13 == 0) {
        return r12;
    }

    rb = rd32(0x8c0a758c);
    if (rb != 0) {
        a.r[0] = r13; a.r[1] = 0; a.r[2] = 0; a.r[3] = 0;
        r12 = tc_call(0x8c04dc10, &a);
    } else if (rd32(0x8c0a7588) != 0) {
        a.r[0] = r13; a.r[1] = 0; a.r[2] = 2; a.r[3] = 0;
        r12 = tc_call(0x8c04e520, &a);
    } else if (rb == 0) {
        a.r[0] = r13; a.r[1] = 0; a.r[2] = 2; a.r[3] = 0;
        r12 = tc_call(0x8c04f89c, &a);
    } else {
        a.r[0] = r13; a.r[1] = 0; a.r[2] = 2; a.r[3] = 0;
        r12 = tc_call(0x8c04db8c, &a);
    }

    if (rd32(0x8c0a7588) != 0) {
        a.r[0] = r13; a.r[1] = 0; a.r[2] = 0; a.r[3] = 0;
        tc_call(0x8c04e50e, &a);
        wr32(0x8c0a7588, 0);
        return r12;
    }
    if (r13 == 0) {
        return r12;
    }

    if (rd32(0x8c0a758c) != 0) {
        a.r[0] = r13; a.r[1] = 0; a.r[2] = 0; a.r[3] = 0;
        tc_call(0x8c04d9de, &a);
    } else {
        a.r[0] = r13; a.r[1] = 0; a.r[2] = 0; a.r[3] = 0;
        tc_call(0x8c04f854, &a);
    }
    return r12;
}
