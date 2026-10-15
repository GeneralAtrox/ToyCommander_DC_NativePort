#include "tc_rt.h"

/* fabs: clears the sign bit, same as the SH-4 fabs instruction. */
static f32 fabs_f32(f32 x)
{
    union {
        u32 u;
        f32 f;
    } v;

    v.f = x;
    v.u &= 0x7fffffffu;
    return v.f;
}

u32 fn_8c041dd8(s32 param_1, s32 param_2, s32 param_3, u32 param_4, u32 param_5)
{
    /* r15 at entry is 0x8cffe000; 5 pushes (20 bytes) and add #-0x18 give this frame. */
    u32 frame = 0x8cffe000u - 0x2cu;
    u32 r0;
    u32 r12;
    u32 r13;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;

    wr32(frame + 0x4u, (u32)param_1);
    if (rd32(0x8c0a7304u) != 0) {
        return 1;
    }

    fr9 = rdf32(param_4);
    fr6 = rdf32(param_5);
    fr8 = rdf32(param_4 + 0x4u);
    fr7 = rdf32(param_5 + 0x4u);
    fr5 = rdf32(param_4 + 0x8u);
    fr4 = rdf32(param_5 + 0x8u);
    fr9 = fr9 - fr6;
    fr8 = fr8 - fr7;
    fr5 = fr5 - fr4;
    r12 = (u32)param_1;
    r13 = 0xffffffffu;
    wrf32(frame + 0x14u, fr5);
    wrf32(frame + 0x10u, fr8);
    wrf32(frame + 0xcu, fr9);
    {
        TcArgs args = {0};

        args.r[0] = frame + 0xcu;
        args.r[1] = (u32)param_1 + 0xcu;
        fr0 = tc_callf(0x8c0612ccu, &args);
    }
    fr0 = fabs_f32(fr0);
    wrf32(frame, fr0);

    fr3 = rdf32(0x8c041edcu);
    if (fr3 > fr0) {
        return 0;
    }

    fr2 = rdf32(frame);
    fr3 = rdf32(0x8c041ee0u);
    if (fr2 > fr3) {
        fr1 = 1.0f;
        wrf32(frame, fr1);
    } else {
        fr0 = rdf32(frame);
        fr1 = rdf32(0x8c041ee4u);
        fr0 = fr0 * fr1;
        wrf32(frame, fr0);
    }

    r0 = rd32((u32)param_2 + 0x64u);
    if ((r0 & 0x80u) != 0) {
        u32 r4 = rd32((u32)param_2 + 0x10cu);

        if ((s32)rd32(r4 + 0x144u) > 0) {
            TcArgs args = {0};

            args.r[0] = (u32)param_2;
            r0 = tc_call(0x8c041cd8u, &args);
            if (r0 == 0) {
                r12 = 0;
            }
            r13 = 0x40000001u;
        }
    }

    if (r13 == 0xffffffffu) {
        r0 = rd32((u32)param_3 + 0x64u);
        if ((r0 & 0x80u) != 0) {
            u32 r4 = rd32((u32)param_3 + 0x10cu);

            if ((s32)rd32(r4 + 0x144u) > 0) {
                TcArgs args = {0};

                args.r[0] = (u32)param_3;
                r0 = tc_call(0x8c041cd8u, &args);
                if (r0 == 0) {
                    r12 = 0;
                }
                r13 = 0x40000001u;
            }
        }
    }

    if ((s32)r13 > 0) {
        TcArgs args = {0};
        TcArgs args2 = {0};

        fr3 = rdf32(frame);
        wrf32(frame + 0x8u, fr3);
        wr32(frame + 0x4u, r12);

        args.r[0] = r13;
        r0 = tc_call(0x8c040ff2u, &args);

        wr32(frame - 0x4u, 1u);
        fr4 = rdf32(frame + 0x8u);

        args2.r[0] = r0;
        args2.r[1] = rd32(frame + 0x4u);
        args2.r[2] = 0u;
        args2.r[3] = 0u;
        args2.fr[0] = fr4;
        args2.s[0] = 1u;
        tc_callf(0x8c04ba3au, &args2);

        return 1;
    }

    return 0;
}
