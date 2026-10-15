#include "tc_rt.h"

void fn_8c026fc0(s32 param_1)
{
    TcArgs a = { { 0, 0, 0, 0 }, { 0 } };
    u32 r12 = (u32)param_1;
    u32 r1;
    u32 r8;
    u32 ret;

    wr32(0x8c0a4110u, rd32(0x8c0a4110u) & 0xfffffe7fu);
    wr32(0x8c0c73d4u, 0x8c0c7588u);
    wr32(0x8c0c78a0u, 0x8c0c73d8u);

    r1 = rd32(0x8c0c73d8u + 0xd8u);
    wr32(0x8c0c73d8u + 0xdcu, r1);
    r1 = rd32(0x8c0c73d8u + 0xe4u);
    wr32(0x8c0c73d8u + 0xe8u, r1);

    wr32(rd32(0x8c0c78a0u) + 0x74u, 0);
    wr32(rd32(0x8c0c78a0u) + 0x78u, 0);
    wr32(rd32(0x8c0c78a0u) + 0x7cu, 0);

    a.r[0] = 0x8c0a4110u;
    tc_call(0x8c026c64u, &a);

    a.r[0] = 0;
    tc_call(0x8c053f54u, &a);
    tc_call(0x8c026c3eu, &a);

    wr32(0x8c0a412cu, 0);
    if (rd32(0x8c0a5b6cu) == 0) {
        tc_call(0x8c0289a4u, &a);
    }

    if (r12 == 0 && rd8(0x8c0a5d08u) != 0) {
        tc_call(0x8c026c18u, &a);
        a.r[0] = r12;
        tc_call(0x8c026d90u, &a);
        return;
    }

    a.r[0] = 0x8c0a5c08u;
    a.r[1] = rd32(0x8c0d21c8u) + 1;
    tc_call(0x8c04c994u, &a);
    tc_call(0x8c04176cu, &a);

    a.r[0] = 0x8c0a5c08u;
    a.r[1] = 0;
    if (tc_call(0x8c0417f4u, &a) == 0) {
        a.r[0] = 0x8c09f79cu;
        a.r[1] = 751u;
        a.s[0] = 0x8c09f844u;
        a.s[1] = 0x8c0a5c08u;
        tc_call(0x8c0163e6u, &a);
    }

    r8 = rd32(0x8c0c78a0u) + 0xdcu;
    a.r[0] = r12;
    ret = tc_call(0x8c026d90u, &a);
    wr32(r8, ret);
    tc_call(0x8c018ec8u, &a);
    a.rlo[0] = 0x8c0a5d08u;
    a.rlo[1] = 0x8c0a5c08u;
    tc_call(0x8c067e88u, &a);
}
