#include "tc_rt.h"

void fn_8c072148(u32 param_1, u32 param_2, u32 param_3, u32 param_r5)
{
    TcArgs args = { {0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0} };
    u32 r14v;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 g3;

    r14v = sh4_r(14);

    /* mov.l r13,@-r15 : r13 is the entry r14 */
    wr32(0x8cffdffcu, r14v);
    /* sts.l PR,@-r15 : not modelled */
    /* mov.l r7,@(4,r15) */
    wr32(0x8cffdff4u, param_3);

    fr3 = rdf32(param_2);
    fr4 = rdf32(param_1);
    fr5 = rdf32(0x8c0fd600u);
    fr4 = fr4 - fr3;
    fr3 = 1e-6f;
    fr6 = rdf32(0x8c0fd5fcu);
    fr2 = fr4;
    fr2 = (fr2 < 0.0f) ? -fr2 : fr2;

    if (fr2 > fr3) {
        fr2 = rdf32(param_1);
        fr1 = fr4;
        fr2 = fr2 - fr6;
        fr4 = fr2;
        fr4 = fr4 / fr1;
    } else {
        fr4 = 1.0f;
    }

    wrf32(r14v, fr6);
    wrf32(r14v + 0xcu, fr5);

    fr3 = rdf32(param_2 + 4u);
    fr8 = rdf32(param_2);
    fr6 = rdf32(param_1 + 4u);
    fr3 = fr3 * fr8;
    fr0 = fr4;
    fr2 = rdf32(param_1 + 8u);
    fr7 = fr3;
    fr7 = fr7 - fr6;
    fr3 = rdf32(param_2 + 8u);
    fr3 = fr3 * fr8;
    fr6 = fr6 + fr0 * fr7;
    fr8 = fr3;
    fr8 = fr8 - fr2;
    fr3 = fr6;
    fr3 = fr3 * fr5;
    wrf32(r14v + 4u, fr3);
    fr3 = rdf32(param_1 + 8u);
    fr3 = fr3 + fr0 * fr8;
    fr3 = fr3 * fr5;
    wrf32(r14v + 8u, fr3);

    /* fmov.s fr4,@r15 : r15 = 0x8cffdff0 */
    wrf32(0x8cffdff0u, fr4);

    args.r[0] = r14v;
    args.r[1] = param_r5;
    args.r[2] = param_3;
    args.r[3] = r14v;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    args.fr[3] = fr7;
    args.fr[4] = fr8;
    (void)tc_call(0x8c074e84u, &args);

    wr32(r14v, 0xe0000000u);
    g3 = rdf32(0x8c0fc3b0u);
    wrf32(r14v + 0x20u, g3);

    sh4_set_r(14, r14v + 0x40u);
}
