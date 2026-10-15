#include "tc_rt.h"

/* Argument block for a call that compares r4, r6 and fr4..fr7 */
static TcArgs make_args(u32 r4v, u32 r6v, f32 f4, f32 f5, f32 f6, f32 f7)
{
    TcArgs args = {0};
    args.r[0] = r4v;
    args.r[2] = r6v;
    args.fr[0] = f4;
    args.fr[1] = f5;
    args.fr[2] = f6;
    args.fr[3] = f7;
    return args;
}

void fn_8c015f9c(u32 param_r4, s32 param_r6, f32 param_fr4, f32 param_fr5, f32 param_fr6)
{
    u32 sp = 0x8cffe000u;
    u32 frame = sp - 40u;
    u32 r4 = param_r4;
    s32 r6 = param_r6;
    u32 r13;
    u32 v;
    f32 fr1 = 0.0f;
    f32 fr2 = 0.0f;
    f32 fr3 = 0.0f;
    f32 fr4 = param_fr4;
    f32 fr5 = param_fr5;
    f32 fr6 = param_fr6;
    f32 fr7 = 0.0f;

    /* prologue: sts.l PR is not modelled, PR is not part of the runtime API */
    wr32(sp - 4u, sh4_r(13));
    wr32(sp - 8u, sh4_r(12));
    wr32(sp - 12u, sh4_r(11));
    wrf32(frame + 0u, fr4);
    wrf32(frame + 4u, fr5);
    if (r6 <= 0 || r6 > 12) {
        return;
    }

    fr3 = rdf32(frame + 0u);
    fr5 = rdf32(0x8c016104u);
    fr4 = rdf32(0x8c016108u);
    fr3 = fr3 - fr5;
    r6 = r6 - 1;
    wrf32(frame + 0u, fr3);
    fr2 = rdf32(frame + 4u);
    fr2 = fr2 + fr4;
    wrf32(frame + 4u, fr2);
    fr3 = rdf32(r4);
    fr4 = rdf32(0x8c01610cu);
    fr2 = rdf32(frame + 0u);
    fr3 = fr3 * fr4;
    fr3 = fr3 / fr6;
    fr2 = fr2 + fr3;
    wrf32(frame + 0u, fr2);
    fr3 = rdf32(r4 + 8u);
    fr2 = rdf32(frame + 4u);
    fr3 = fr3 * fr4;
    r4 = 3u;
    fr3 = fr3 / fr6;
    fr2 = fr2 + fr3;
    wrf32(frame + 4u, fr2);

    {
        TcArgs args = {0};
        args.r[0] = r4;
        args.r[2] = (u32)r6;
        args.rlo[0] = r4;
        args.rlo[1] = (u32)r6;
        args.rlo[2] = 12u;
        args.rlo[3] = 0x8c067dc0u;
        v = tc_call(0x8c067dc0u, &args) + 1u;
    }
    wr32(frame + 0x14u, v);

    {
        TcArgs args = {0};
        args.r[0] = r4;
        args.r[2] = (u32)r6;
        args.rlo[0] = r4;
        args.rlo[1] = (u32)r6;
        args.rlo[2] = 12u;
        args.rlo[3] = 0x8c067c64u;
        r13 = tc_call(0x8c067c64u, &args);
    }

    /* shll2 r13, then the delay slot loads the table entry before the call */
    r13 = r13 << 2;
    r13 = rd32(0x8c0a40acu + r13);
    {
        TcArgs args = {0};
        tc_call(0x8c014d18u, &args);
    }

    fr3 = rdf32(0x8c016124u);
    fr6 = rdf32(0x8c016128u);
    fr4 = rdf32(0x8c01612cu);
    wrf32(0x8c0a77a0u, fr3);
    fr3 = rdf32(frame + 4u);
    fr3 = fr3 + fr6;
    wrf32(frame + 8u, fr3);
    fr2 = rdf32(frame + 0u);
    fr2 = fr2 + fr6;
    wrf32(frame + 12u, fr2);
    fr1 = rdf32(frame + 0u);
    fr5 = rdf32(frame + 4u);
    fr1 = fr1 + fr4;
    wrf32(frame + 16u, fr1);
    v = rd32(frame + 0x14u);
    fr5 = fr5 + fr4;

    if (v == 2u) {
        /* LAB_8c016074 */
        fr6 = rdf32(frame + 0u);
        fr7 = rdf32(frame + 4u);
        fr2 = rdf32(0x8c016134u);
        fr1 = 1.0f;
        fr5 = rdf32(frame + 4u);
        fr6 = fr6 + fr2;
        fr1 = -fr1;
        fr3 = 1.0f;
        fr5 = fr5 + fr1;
        fr7 = fr7 + fr3;
        fr3 = rdf32(0x8c016138u);
        fr4 = rdf32(frame + 0u);
        fr4 = fr4 + fr3;
        {
            TcArgs args = make_args(r13, (u32)r6, fr4, fr5, fr6, fr7);
            tc_call(0x8c0512d0u, &args);
        }

        fr6 = rdf32(frame + 0u);
        fr3 = rdf32(0x8c016134u);
        fr7 = rdf32(frame + 4u);
        fr1 = rdf32(0x8c016138u);
        fr7 = fr7 + fr3;
        fr3 = 1.0f;
        fr5 = rdf32(frame + 4u);
        fr4 = rdf32(frame + 0u);
        fr3 = -fr3;
        fr5 = fr5 + fr1;
        fr2 = 1.0f;
        fr4 = fr4 + fr3;
        fr6 = fr6 + fr2;
        {
            TcArgs args = make_args(r13, (u32)r6, fr4, fr5, fr6, fr7);
            tc_call(0x8c0512d0u, &args);
        }
    } else if (v == 3u) {
        /* LAB_8c0160c6 */
        fr6 = rdf32(0x8c0a77a0u);
        fr4 = rdf32(frame + 0u);
        {
            TcArgs args = make_args(r13, (u32)r6, fr4, fr5, fr6, fr7);
            tc_call(0x8c014d28u, &args);
        }
        fr5 = rdf32(frame + 8u);
        fr6 = rdf32(0x8c0a77a0u);
        fr4 = rdf32(frame + 16u);
        {
            TcArgs args = make_args(r13, (u32)r6, fr4, fr5, fr6, fr7);
            tc_call(0x8c014d28u, &args);
        }
        fr5 = rdf32(frame + 8u);
        fr6 = rdf32(0x8c0a77a0u);
        fr4 = rdf32(frame + 12u);
        {
            TcArgs args = make_args(r13, (u32)r6, fr4, fr5, fr6, fr7);
            tc_call(0x8c014d56u, &args);
        }
    } else {
        /* LAB_8c016064 */
        fr7 = rdf32(frame + 8u);
        fr6 = rdf32(frame + 12u);
        fr4 = rdf32(frame + 16u);
        {
            TcArgs args = make_args(r13, (u32)r6, fr4, fr5, fr6, fr7);
            tc_call(0x8c0512d0u, &args);
        }
    }

    /* LAB_8c0160f0 */
    fr3 = rdf32(0x8c016144u);
    wrf32(0x8c0a77a0u, fr3);
}
