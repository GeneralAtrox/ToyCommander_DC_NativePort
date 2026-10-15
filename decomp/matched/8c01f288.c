#include "tc_rt.h"

void fn_8c01f288(s32 param_r4, f32 param_fr4)
{
    /* r15 is 0x8cffe000 at entry. The prologue pushes r13, r12, r11 and PR (the caller's values
       are not inputs, so those stores are not modelled) and reserves 16 bytes: sp = r15 after it. */
    u32 sp = 0x8cffdfe0u;
    u32 r4 = (u32)param_r4;
    u32 r13;
    u32 o;
    u32 y;
    u32 z;
    u32 r4f;
    TcArgs args;
    f32 fr3;
    f32 fr4 = param_fr4;
    f32 fr5 = 0.0f;
    f32 fr6 = 0.0f;
    f32 fr7 = 0.0f;
    f32 fr8 = 0.0f;
    f32 fr9 = 0.0f;

    wrf32(sp, fr4);                          /* 8c01f28e: fmov.s fr4,@r15 (delay slot, always runs) */
    if (r4 == 0) {
        return;                              /* 8c01f298: bra epilogue */
    }

    if (r4 == 0xffffffffu) {                 /* 8c01f2a2: cmp/eq #-1 */
        r4 = rd32(0x8c0a72bcu);
    }

    r13 = (r4 - 1u) << 2;                    /* r13 = (r4 - 1) * 4 */
    o = rd32(rd32(rd32(0x8c0c78a0u) + 0x1c8u) + r13);
    z = rd32(o + 0x108u);                    /* r4 = r12 = [o+0x108] */
    y = rd32(o + 0x100u);

    if ((s32)rd32(y) < 2) {
        return;                              /* 8c01f2c6: bf epilogue (cmp/ge #2) */
    }
    if ((s32)rd32(y) < 5) {
        /* 8c01f3a0 */
        fr3 = rdf32(sp);
        wrf32(z + 0x2cu, fr3);
    } else {
        /* 8c01f2d4 */
        if ((rd32(z + 0x30u) & 1u) == 0) {
            r4f = 0;                         /* 8c01f32e */
        } else {
            r4f = 1;                         /* 8c01f32a */
            if (rd32(z + 0x34u) != 0 && (rd8(z + 0x30u) & 1u) != 0) {
                /* 8c01f2f2: call 8c062d38(sp+4, z, [z+0x34]+0xc) */
                args.r[0] = sp + 4u;
                args.r[1] = z;
                args.r[2] = rd32(z + 0x34u) + 0xcu;
                args.fr[0] = fr4;
                args.fr[1] = fr5;
                args.fr[2] = fr6;
                args.fr[3] = fr7;
                args.fr[4] = fr8;
                args.fr[5] = fr9;
                (void)tc_call(0x8c062d38u, &args);

                /* 8c01f30a..8c01f322 */
                fr7 = rdf32(z + 0x24u);
                fr8 = rdf32(sp + 4u);
                fr5 = rdf32(z + 0x28u);
                fr9 = rdf32(sp + 8u);
                fr7 = fr7 - fr8;
                fr6 = rdf32(z + 0x2cu);
                fr4 = rdf32(sp + 0xcu);
                fr5 = fr5 - fr9;
                fr6 = fr6 - fr4;
                wrf32(z + 0x2cu, fr6);
                wrf32(z + 0x28u, fr5);
                wrf32(z + 0x24u, fr7);
                wr32(z + 0x30u, rd32(z + 0x30u) & 0xfffffffeu);
            }
        }

        /* 8c01f330 */
        fr3 = rdf32(sp);
        wrf32(z + 0x2cu, fr3);
        if (r4f != 0 && rd32(z + 0x34u) != 0 && (rd8(z + 0x30u) & 1u) != 1u) {
            /* 8c01f34e: call 8c062d38(sp+4, z, [z+0x34]+0xc) */
            args.r[0] = sp + 4u;
            args.r[1] = z;
            args.r[2] = rd32(z + 0x34u) + 0xcu;
            args.fr[0] = fr4;
            args.fr[1] = fr5;
            args.fr[2] = fr6;
            args.fr[3] = fr7;
            args.fr[4] = fr8;
            args.fr[5] = fr9;
            (void)tc_call(0x8c062d38u, &args);

            /* 8c01f35c..8c01f37c */
            fr5 = rdf32(z + 0x24u);
            fr9 = rdf32(sp + 4u);
            fr6 = rdf32(z + 0x28u);
            fr8 = rdf32(sp + 8u);
            fr5 = fr5 + fr9;
            fr7 = rdf32(z + 0x2cu);
            fr4 = rdf32(sp + 0xcu);
            fr6 = fr6 + fr8;
            fr7 = fr7 + fr4;
            wrf32(z + 0x2cu, fr7);
            wrf32(z + 0x28u, fr6);
            wrf32(z + 0x24u, fr5);
            wr32(z + 0x30u, rd32(z + 0x30u) | 1u);
        }
    }

    /* 8c01f3a6 */
    wr32(o + 0x68u, rd32(o + 0x68u) | 0x10u);
    if ((rd32(o + 0x64u) & 0x10u) == 0) {
        /* 8c01f3b8: call 8c04472a(o + 0xa4) */
        args.r[0] = o + 0xa4u;
        args.fr[0] = fr4;
        args.fr[1] = fr5;
        args.fr[2] = fr6;
        args.fr[3] = fr7;
        args.fr[4] = fr8;
        args.fr[5] = fr9;
        (void)tc_call(0x8c04472au, &args);
    }
}
