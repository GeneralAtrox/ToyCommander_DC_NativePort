#include "tc_rt.h"

/* Float with bit pattern 0xb8d1b717, loaded through FPUL in the original. */
static f32 bits_to_f32(u32 bits)
{
    union {
        u32 u;
        f32 f;
    } v;

    v.u = bits;
    return v.f;
}

static u32 call_8c05d566(u32 r4, u32 r5, u32 r6)
{
    TcArgs args = {0};

    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    return tc_call(0x8c05d566u, &args);
}

static u32 call_8c07eadc(u32 r4, u32 r5, f32 fr4, f32 fr5)
{
    TcArgs args = {0};

    args.r[0] = r4;
    args.r[1] = r5;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    return tc_call(0x8c07eadcu, &args);
}

u32 fn_8c05ea88(s32 param_1, u32 param_2, u32 param_3)
{
    u32 frame;
    u32 src2;
    u32 src3;
    u32 sp;
    u32 b;
    u32 i;
    TcArgs args = {0};
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;

    /* r15 after the prologue: entry 0x8cffe000 - 0x58 */
    frame = 0x8cffdfa8u;

    wr32(frame, (u32)param_1);

    src2 = rd32(param_2) + 4u;
    src3 = rd32(param_3) + 4u;

    (void)call_8c05d566(frame + 0x30u, src2, param_2 + 4u);
    (void)call_8c05d566(frame + 0x24u, src3, param_3 + 4u);

    fr4 = rdf32(src2 + 0x0cu);
    fr5 = rdf32(src3 + 0x0cu);
    b = call_8c07eadc(frame + 0x30u, frame + 0x24u, fr4, fr5);
    if (b == 0u) {
        return 0u;
    }

    (void)call_8c05d566(frame + 0x30u, src2 + 0x10u, param_2 + 4u);
    (void)call_8c05d566(frame + 0x24u, src2 + 0x1cu, param_2 + 4u);
    (void)call_8c05d566(frame + 0x18u, src3 + 0x10u, param_3 + 4u);
    (void)call_8c05d566(frame + 0x0cu, src3 + 0x1cu, param_3 + 4u);

    /* stack arguments of the 0x8c080938 call: sp = frame - 4 */
    sp = frame - 4u;
    wr32(sp, frame + 0x0cu);
    wr32(sp + 0x0cu, src3 + 0x28u);
    wr32(sp + 0x08u, src2 + 0x28u);

    fr6 = rdf32(src3 + 0x28u);
    fr7 = rdf32(src3 + 0x2cu);
    fr4 = rdf32(src2 + 0x28u);
    fr5 = rdf32(src2 + 0x2cu);

    args.r[0] = rd32(sp + 0x04u);
    args.r[1] = frame + 0x30u;
    args.r[2] = frame + 0x24u;
    args.r[3] = frame + 0x18u;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    args.fr[3] = fr7;
    for (i = 0u; i < 8u; i++) {
        args.s[i] = rd32(sp + 4u * i);
    }
    (void)tc_call(0x8c080938u, &args);

    fr2 =rdf32(rd32(frame) + 0x18u);
    fr3 = bits_to_f32(0xb8d1b717u);
    return (fr3 > fr2) ? 1u : 0u;
}
