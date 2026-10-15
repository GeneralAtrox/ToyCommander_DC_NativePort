#include "tc_rt.h"

void fn_8c016574(u32 param_r4, s32 param_r5)
{
    /* r15 after the prologue: 0x8cffe000 - 20 (r13, r12, r11, r10, PR pushed) - 16 (locals).
     * The saved-register slots are not written here: their entry values are not inputs of this function. */
    const u32 frame = 0x8cffdfdcu;
    const u32 r11 = param_r4;
    const u32 r12 = (u32)param_r5;
    u32 r4;
    u32 r5;
    u32 r6;
    u32 a24;
    u32 a28;
    s32 r10;
    TcArgs args = {0};
    f32 fr0;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;
    f32 fr10;
    f32 prod;

    /* 0x8c016574..0x8c016592: copy B+0x24, B+0x28, B+0x2c to A+0, A+4, A+8 */
    a24 = rd32(r12 + 0x24u);
    a28 = rd32(r12 + 0x28u);
    wr32(r11, a24);
    wr32(r11 + 0x4u, a28);
    wr32(r11 + 0x8u, rd32(r12 + 0x2cu));

    r10 = 0;
    while (r10 < 500) {
        /* 0x8c016594..0x8c0165ba: store B+0x3c..0x44, then call 0x8c0612e4 with r4 = B+0x48 */
        r4 = r12 + 0x30u;
        fr6 = rdf32(r4);
        r4 += 4u;
        fr7 = rdf32(r12 + 0x54u);
        r6 = r12 + 0x3cu;
        fr5 = rdf32(r4);
        r4 += 4u;
        fr6 = fr6 * fr7;
        r5 = r6;
        fr4 = rdf32(r4);
        fr5 = fr5 * fr7;
        r5 += 8u;
        fr4 = fr4 * fr7;
        wrf32(r5, fr4);
        r5 -= 4u;
        wrf32(r5, fr5);
        wrf32(r6, fr6);

        args.r[0] = r12 + 0x48u;
        args.r[1] = r5;
        args.r[2] = r6;
        args.fr[0] = fr4;
        args.fr[1] = fr5;
        args.fr[2] = fr6;
        args.fr[3] = fr7;
        fr0 = tc_callf(0x8c0612e4u, &args);

        /* 0x8c0165be..0x8c0165ca: fr3 = sqrt(fr0); the store to @r15 runs in the delay slot */
        fr0 = sh4_fsqrt_rm(fr0);
        fr4 = 1.0f;
        fr4 = fr4 + fr4;
        fr3 = fr0;
        wrf32(frame, fr0);
        if (fr3 > fr4) {
            /* 0x8c0165cc..0x8c0165ec: scale B+0x48..0x50 by 2.0 / sqrt */
            fr7 = fr4;
            fr7 = fr7 / fr3;
            r4 = r12 + 0x48u;
            fr6 = rdf32(r4);
            r4 += 4u;
            r6 = r12 + 0x48u;
            fr5 = rdf32(r4);
            r4 += 4u;
            r5 = r6 + 8u;
            fr4 = rdf32(r4);
            fr4 = fr4 * fr7;
            fr6 = fr6 * fr7;
            fr5 = fr5 * fr7;
            wrf32(r5, fr4);
            r5 -= 4u;
            wrf32(r5, fr5);
            wrf32(r6, fr6);
        }

        /* 0x8c0165ee..0x8c0165f4 */
        fr2 = rdf32(frame);
        fr3 = 0.0f;
        if (fr2 > fr3) {
            /* 0x8c0165f6..0x8c01661e: B+0x3c..0x44 += c0 * B+0x48..0x50 (fmac, c0 at 0x8c0166d0) */
            r6 = r12 + 0x3cu;
            r5 = r12 + 0x48u;
            r4 = r6;
            fr5 = rdf32(r4);
            r4 += 4u;
            fr8 = rdf32(r5);
            r5 += 4u;
            fr4 = rdf32(0x8c0166d0u);
            fr9 = rdf32(r5);
            r5 += 4u;
            fr6 = rdf32(r4);
            r4 += 4u;
            fr10 = fr4;
            fr4 = rdf32(r5);
            fr7 = rdf32(r4);
            fr0 = fr10;
            prod = fr0 * fr9;
            fr6 = fr6 + prod;
            prod = fr0 * fr4;
            fr7 = fr7 + prod;
            prod = fr0 * fr8;
            fr5 = fr5 + prod;
            wrf32(r4, fr7);
            r4 -= 4u;
            wrf32(r4, fr6);
            wrf32(r6, fr5);
        }

        /* 0x8c016620..0x8c01664a: frame+4..12 = c1 * B+0x3c..0x44 */
        r4 = r12 + 0x3cu;
        fr5 = rdf32(r4);
        r4 += 4u;
        fr8 = rdf32(0x8c0166d4u);
        r6 = frame;
        fr6 = rdf32(r4);
        r4 += 4u;
        r6 += 4u;
        fr7 = fr8;
        r5 = r6;
        fr4 = rdf32(r4);
        fr6 = fr6 * fr7;
        r5 += 8u;
        fr5 = fr5 * fr7;
        fr4 = fr4 * fr7;
        r4 = r11;
        fr0 = fr7;
        wrf32(r5, fr4);
        r5 -= 4u;
        wrf32(r5, fr6);
        r5 = r12 + 0x48u;
        wrf32(r6, fr5);

        /* 0x8c01664c..0x8c016688: A+0..8 += c1 * (B+0x48..0x50 / frame+4..12), fmac chain */
        fr9 = rdf32(r5);
        r5 += 4u;
        r6 = r11;
        fr5 = rdf32(r4);
        r4 += 4u;
        fr8 = rdf32(r5);
        r5 += 4u;
        fr7 = rdf32(r4);
        r4 += 4u;
        prod = fr0 * fr9;
        fr5 = fr5 + prod;
        fr4 = rdf32(r5);
        fr6 = rdf32(r4);
        prod = fr0 * fr8;
        fr7 = fr7 + prod;
        prod = fr0 * fr4;
        fr6 = fr6 + prod;
        wrf32(r4, fr6);
        r4 -= 4u;
        wrf32(r4, fr7);
        r5 = frame + 4u;
        r4 = r6;
        wrf32(r6, fr5);

        /* 0x8c01666c..0x8c016690: A+0..8 += c2 * frame+4..12 (c2 at 0x8c0166d8) */
        fr5 = rdf32(r4);
        r4 += 4u;
        fr4 = rdf32(0x8c0166d8u);
        fr9 = rdf32(r5);
        r5 += 4u;
        fr8 = rdf32(r5);
        r5 += 4u;
        fr7 = rdf32(r4);
        r4 += 4u;
        fr10 = fr4;
        fr0 = fr10;
        prod = fr0 * fr9;
        fr5 = fr5 + prod;
        fr4 = rdf32(r5);
        fr6 = rdf32(r4);
        prod = fr0 * fr8;
        fr7 = fr7 + prod;
        r5 = frame + 4u;
        prod = fr0 * fr4;
        fr6 = fr6 + prod;
        wrf32(r4, fr6);
        r4 -= 4u;
        wrf32(r4, fr7);
        wrf32(r6, fr5);

        /* 0x8c016690..0x8c0166ae: B+0x48..0x50 += frame+4..12 */
        r6 = r12 + 0x48u;
        fr9 = rdf32(r5);
        r5 += 4u;
        r4 = r6;
        fr6 = rdf32(r4);
        r4 += 4u;
        fr8 = rdf32(r5);
        r5 += 4u;
        fr7 = rdf32(r4);
        r4 += 4u;
        fr5 = rdf32(r4);
        fr4 = rdf32(r5);
        fr6 = fr6 + fr9;
        fr7 = fr7 + fr8;
        r10 += 16;
        fr5 = fr5 + fr4;
        wrf32(r4, fr5);
        r4 -= 4u;
        wrf32(r4, fr7);
        wrf32(r6, fr6);
    }
}
