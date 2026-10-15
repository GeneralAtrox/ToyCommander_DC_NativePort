#include "tc_rt.h"

/* 1 if 0.0 > x under FPSCR.DN=1 (a denormal operand counts as zero), else 0. */
static u32 sh4_gt0(f32 x)
{
    f32 y = x;
    if (y < 1.17549435e-38f && y > -1.17549435e-38f) {
        y = 0.0f;
    }
    return (0.0f > y) ? 1u : 0u;
}

/* call 8c063588 / 8c063606 with r4 = r4_value (r0 result unused) */
static void call_r4(u32 target, u32 r4_value)
{
    TcArgs a = {0};
    a.r[0] = r4_value;
    (void)tc_call(target, &a);
}

/* call 8c061270 with r4 = addr; return 1 if its fr0 result is negative (0.0 > fr0) */
static u32 gate_at(u32 addr)
{
    TcArgs a = {0};
    f32 f;
    a.r[0] = addr;
    f = tc_callf(0x8c061270u, &a);
    return sh4_gt0(f);
}

u32 fn_8c07f17c(u32 param_1, s32 param_2, s32 param_3)
{
    u32 p = (u32)param_3;

    /* stack locals: r4 at entry-16, r5 at entry-20 (entry r15 = 0x8cffe000) */
    wr32(0x8cffe000u - 16u, param_1);
    wr32(0x8cffe000u - 20u, (u32)param_2);

    call_r4(0x8c063588u, param_1);
    call_r4(0x8c063606u, (u32)param_2);

    if (gate_at(p) == 0u) {
        return 0;
    }
    if (gate_at(p + 0xcu) == 0u) {
        return 0;
    }
    if (gate_at(p + 0x18u) == 0u) {
        return 0;
    }

    call_r4(0x8c063588u, param_1);
    call_r4(0x8c063606u, (u32)param_2 + 0x48u);

    if (gate_at(p + 0x24u) == 0u) {
        return 0;
    }
    if (gate_at(p + 0x30u) == 0u) {
        return 0;
    }
    return gate_at(p + 0x3cu);
}
