#include "tc_rt.h"

static TcArgs zero_args(void)
{
    TcArgs a = { { 0u, 0u, 0u, 0u },
                 { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                 { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
                 { 0u, 0u, 0u, 0u } };
    return a;
}

/* 0x8c06ec10(r4, 4, 5) */
static void call_ec10(u32 p4)
{
    TcArgs a = zero_args();
    a.r[0] = p4;
    a.r[1] = 4u;
    a.r[2] = 5u;
    (void)tc_call(0x8c06ec10u, &a);
}

/* 0x8c06ec80(r4, r5) */
static void call_ec80(u32 p4, u32 p5)
{
    TcArgs a = zero_args();
    a.r[0] = p4;
    a.r[1] = p5;
    (void)tc_call(0x8c06ec80u, &a);
}

void fn_8c07d002(void)
{
    if (rd32(0x8c1128dcu) == 0u) {
        call_ec10(0x8c1128d0u);
    }
    call_ec80(0x8c1128d0u, 0x8c1128b8u);
    if (rd32(0x8c1128ecu) == 0u) {
        call_ec10(0x8c1128e0u);
    }
    call_ec80(0x8c1128e0u, 0x8c1128bcu);

    wr32(0x8c1128b8u, 0u);
    wr32(0x8c1128bcu, 0u);
    wr32(0x8c1128c0u, 0u);
    wr32(0x8c1128f0u, 0u);
    wr32(0x8c1128c4u, 0u);
    wr32(0x8c0ad6a0u, 0xfffffffeu);
    wr32(0x8c0ad6a4u, 0u);
    wr32(0x8c1128f4u, 0u);
    wr32(0x8c0ad6acu, 0u);
}
