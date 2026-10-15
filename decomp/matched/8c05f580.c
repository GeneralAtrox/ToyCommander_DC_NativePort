#include "tc_rt.h"

/* Builds the argument block for a call made with r15 = 0x8cffdfa8 (the frame base).
 * s[0..7] are the words at @(0,r15)..@(28,r15) as they are at the call. */
static TcArgs make_args(u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs a;
    u32 i;

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    for (i = 0; i < 8; i++) {
        a.fr[i] = 0.0f;
        a.s[i] = rd32(0x8cffdfa8u + 4 * i);
    }
    for (i = 0; i < 4; i++) {
        a.rlo[i] = 0;
    }
    return a;
}

u32 fn_8c05f580(u32 param_2, u32 param_3)
{
    u32 sp = 0x8cffdfa8u;
    u32 i2;
    u32 i3;
    u32 ret;
    f32 f4;
    f32 f5;
    f32 f6;
    f32 flag;
    TcArgs a;

    wr32(sp, param_2);
    i2 = rd32(param_2);
    i3 = rd32(param_3);

    a = make_args(sp + 0x38, i2 + 4, param_2 + 4, 0);
    (void)tc_call(0x8c05d566u, &a);
    a = make_args(sp + 0x2c, i3 + 4, param_3 + 4, 0);
    (void)tc_call(0x8c05d566u, &a);

    a = make_args(sp + 0x38, sp + 0x2c, 0, 0);
    f4 = rdf32(i2 + 0x10);
    f5 = rdf32(i3 + 0x10);
    a.fr[0] = f4;
    a.fr[1] = f5;
    ret = tc_call(0x8c07eadc, &a);
    if (ret == 0) {
        return 0;
    }

    a = make_args(sp + 0x2c, i3 + 0x14, param_3 + 4, 0);
    (void)tc_call(0x8c05d566u, &a);
    a = make_args(sp + 0x20, i3 + 0x20, param_3 + 4, 0);
    (void)tc_call(0x8c05d566u, &a);

    wr32(sp, i3 + 0x2c);
    f6 = rdf32(i3 + 0x30);
    f4 = rdf32(i2 + 0x10);
    f5 = rdf32(i3 + 0x2c);
    a = make_args(sp + 4, sp + 0x38, sp + 0x2c, sp + 0x20);
    a.fr[0] = f4;
    a.fr[1] = f5;
    a.fr[2] = f6;
    (void)tc_call(0x8c07e4beu, &a);

    flag = rdf32(sp + 0x1c);
    return (0.0f > flag) ? 1u : 0u;
}
