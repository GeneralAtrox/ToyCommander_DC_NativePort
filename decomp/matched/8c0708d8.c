#include "tc_rt.h"

u32 fn_8c0708d8(s32 param_2, s32 param_3, s32 param_4, s32 param_5)
{
    TcArgs args = {{0, 0, 0, 0},
                   {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                   {0, 0, 0, 0, 0, 0, 0, 0},
                   {0, 0, 0, 0}};
    u32 sp;
    u32 a;
    u32 b;
    u32 c;
    f32 f;

    /* r15 after "sts.l PR,@-r15" and "add #-0x10,r15" */
    sp = 0x8cffdfecu;

    wr32(sp, (u32)param_2);

    a = (u32)param_3 * 12u + rd32(0x8c0fc38cu);
    wr32(sp + 8u, a);
    b = (u32)param_4 * 12u + rd32(0x8c0fc38cu);
    wr32(sp + 4u, b);
    c = (u32)param_5 * 12u + rd32(0x8c0fc38cu);
    wr32(sp + 0xcu, c);

    /* call 0x8c063588 (void) */
    args.r[0] = rd32(sp + 8u);
    args.r[1] = a;
    args.r[2] = b;
    args.r[3] = c;
    (void)tc_call(0x8c063588u, &args);

    /* call 0x8c061210 (returns f32, unused) */
    args.r[0] = rd32(sp + 4u);
    (void)tc_callf(0x8c061210u, &args);

    /* call 0x8c061270 (returns f32 in fr0) */
    args.r[0] = rd32(sp + 0xcu);
    f = tc_callf(0x8c061270u, &args);

    /* fr4 = fr0, negated when the saved first argument is non-zero */
    if (rd32(sp) != 0u) {
        f = -f;
    }

    /* fcmp/gt fr3,fr4 with fr3 = 0.0; denormals count as zero (FPSCR.DN),
     * so "fr4 > 0" is "fr4 >= smallest normal" */
    if (f >= 1.1754944e-38f) {
        return 0u;
    }
    return 1u;
}
