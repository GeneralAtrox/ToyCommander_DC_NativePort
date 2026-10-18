#include "tc_rt.h"

void fn_8c035a0c(s32 param_r4)
{
    /* Frame base: r15 after the prologue (not given by the signature). */
    u32 sp = 0x8cffdfc0u;
    u32 p;
    u32 i;
    u32 t;
    /* Literal-pool floats at 0x8c035b10 and 0x8c035b20 (values not annotated). */
    f32 l1 = 1e-06f;
    f32 l2 = 0.0909090862f;
    f32 ret1;
    TcArgs a = { { 0, 0, 0, 0 }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };

    p = rd32((u32)param_r4 + 0x108u);
    if (rd32(p + 0x114u) != 0) {
        return;
    }

    wr32(sp, (u32)param_r4);

    a.r[0] = p + 0xa8u;
    ret1 = tc_callf(0x8c0612e4u, &a);
    if (l1 > ret1) {
        wrf32(p + 0xa8u, 0.0f);
        wrf32(p + 0xb0u, 0.0f);
        wrf32(p + 0xacu, 0.0f);
    }

    for (i = 0; i < 12; i++) {
        wr32(sp + 4u + 4u * i, rd32(p + 4u * i));
    }

    a.r[0] = p + 0x54u;
    a.r[1] = p;
    (void)tc_call(0x8c0633cc, &a);

    a.r[0] = sp + 4u;
    a.r[1] = p;
    t = tc_call(0x8c06322c, &a);
    if (t == 0) {
        wr32(rd32(sp) + 0x68u, rd32(rd32(sp) + 0x68u) | 1u);
    }

    a.r[0] = p + 0x78u;
    a.r[1] = p;
    a.r[2] = p + 0x54u;
    (void)tc_call(0x8c06315a, &a);

    a.r[0] = p + 0x78u;
    a.r[1] = p + 0x78u;
    a.fr[0] = l2;
    (void)tc_call(0x8c06263a, &a);

    a.r[0] = p + 0xc0u;
    a.r[1] = p + 0x78u;
    a.r[2] = p + 0xccu;
    (void)tc_call(0x8c062d38, &a);
}
