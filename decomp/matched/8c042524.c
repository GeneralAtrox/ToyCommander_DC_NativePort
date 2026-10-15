#include "tc_rt.h"

void fn_8c042524(u32 param_2, u32 param_3, u32 param_4, u32 param_5)
{
    /* r15 after the prologue: 0x8cffe000 at entry, minus 8 for the r13 and PR pushes, minus 0x60 for the frame. */
    u32 sp = 0x8cffdf98u;
    TcArgs args = {0};
    u32 c;
    u32 b;
    f32 r1;
    f32 r2;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;
    f32 fr10;

    wr32(sp + 0x14, param_3);
    wr32(sp + 0x10, param_4);

    /* D - C, stored at sp+0x54..0x5c */
    fr6 = rdf32(param_4);
    fr9 = rdf32(param_5);
    fr7 = rdf32(param_4 + 4);
    fr8 = rdf32(param_5 + 4);
    fr9 = fr9 - fr6;
    fr4 = rdf32(param_4 + 8);
    fr5 = rdf32(param_5 + 8);
    fr8 = fr8 - fr7;
    fr5 = fr5 - fr4;
    wrf32(sp + 0x5c, fr5);
    wrf32(sp + 0x58, fr8);
    wrf32(sp + 0x54, fr9);

    args.r[0] = sp + 0x54;
    args.r[1] = sp + 0x58;
    args.r[2] = param_4 + 8;
    args.r[3] = sp + 0x54;
    r1 = tc_callf(0x8c0612e4u, &args);

    /* B - C, stored at sp+0x48..0x50 */
    wrf32(sp + 0xc, r1);
    c = rd32(sp + 0x10);
    b = rd32(sp + 0x14);
    fr7 = rdf32(c);
    fr8 = rdf32(b);
    fr6 = rdf32(c + 4);
    fr9 = rdf32(b + 4);
    fr8 = fr8 - fr7;
    fr4 = rdf32(c + 8);
    fr5 = rdf32(b + 8);
    fr9 = fr9 - fr6;
    fr5 = fr5 - fr4;
    wrf32(sp + 0x50, fr5);
    wrf32(sp + 0x4c, fr9);
    wrf32(sp + 0x48, fr8);

    args.r[0] = sp + 0x48;
    args.r[1] = sp + 0x4c;
    args.r[2] = c + 8;
    args.r[3] = sp + 0x48;
    r2 = tc_callf(0x8c0612e4u, &args);
    wrf32(sp + 0x8, r2);

    fr3 = rdf32(sp + 0xc);
    if (fr3 == 0.0f || r2 == 0.0f) {
        wrf32(param_2, 0.0f);
        wrf32(param_2 + 8, 0.0f);
        wrf32(param_2 + 4, 0.0f);
    } else {
        fr3 = sh4_fsrra(fr3);
        wrf32(sp + 4, fr3);
        fr2 = rdf32(sp + 8);
        fr2 = sh4_fsrra(fr2);
        wrf32(sp, fr2);

        /* V1 * s1, stored at sp+0x30..0x38 */
        fr5 = rdf32(sp + 0x54);
        fr3 = rdf32(sp + 4);
        fr6 = rdf32(sp + 0x58);
        fr4 = rdf32(sp + 0x5c);
        fr5 = fr5 * fr3;
        fr6 = fr6 * fr3;
        fr4 = fr4 * fr3;
        wrf32(sp + 0x38, fr4);
        wrf32(sp + 0x34, fr6);
        wrf32(sp + 0x30, fr5);

        /* V2 * s2, stored at sp+0x24..0x2c */
        fr3 = rdf32(sp);
        fr6 = rdf32(sp + 0x48);
        fr6 = fr6 * fr3;
        fr5 = rdf32(sp + 0x4c);
        fr4 = rdf32(sp + 0x50);
        fr5 = fr5 * fr3;
        fr4 = fr4 * fr3;
        wrf32(sp + 0x2c, fr4);
        wrf32(sp + 0x28, fr5);
        wrf32(sp + 0x24, fr6);

        /* sums of the two scaled vectors, stored at sp+0x18..0x20 */
        fr8 = rdf32(sp + 0x30);
        fr7 = rdf32(sp + 0x24);
        fr9 = rdf32(sp + 0x34);
        fr6 = rdf32(sp + 0x28);
        fr8 = fr8 + fr7;
        fr5 = rdf32(sp + 0x38);
        fr4 = rdf32(sp + 0x2c);
        fr9 = fr9 + fr6;
        fr5 = fr5 + fr4;
        wrf32(sp + 0x20, fr5);
        wrf32(sp + 0x1c, fr9);
        wrf32(sp + 0x18, fr8);

        /* cross(V1, V2), stored at sp+0x24..0x2c */
        fr10 = rdf32(sp + 0x54);
        fr7 = rdf32(sp + 0x4c);
        fr6 = rdf32(sp + 0x48);
        fr9 = rdf32(sp + 0x58);
        fr4 = rdf32(sp + 0x50);
        fr5 = rdf32(sp + 0x5c);
        fr3 = fr9;
        fr9 = fr9 * fr6;
        fr3 = fr3 * fr4;
        fr2 = fr5;
        fr5 = fr5 * fr6;
        fr2 = fr2 * fr7;
        fr8 = fr3;
        fr3 = fr10;
        fr10 = fr10 * fr7;
        fr3 = fr3 * fr4;
        fr8 = fr8 - fr2;
        fr4 = fr10;
        fr4 = fr4 - fr9;
        fr5 = fr5 - fr3;
        wrf32(sp + 0x2c, fr4);
        wrf32(sp + 0x28, fr5);
        wrf32(sp + 0x24, fr8);

        /* cross(sums, cross), stored at sp+0x30..0x38 */
        fr6 = rdf32(sp + 0x24);
        fr9 = rdf32(sp + 0x18);
        fr7 = rdf32(sp + 0x28);
        fr10 = rdf32(sp + 0x1c);
        fr4 = rdf32(sp + 0x2c);
        fr3 = fr10;
        fr10 = fr10 * fr6;
        fr3 = fr3 * fr4;
        fr5 = rdf32(sp + 0x20);
        fr2 = fr5;
        fr5 = fr5 * fr6;
        fr2 = fr2 * fr7;
        fr8 = fr3;
        fr3 = fr9;
        fr9 = fr9 * fr7;
        fr3 = fr3 * fr4;
        fr8 = fr8 - fr2;
        fr4 = fr9;
        fr4 = fr4 - fr10;
        fr5 = fr5 - fr3;
        wrf32(sp + 0x38, fr4);
        wrf32(sp + 0x34, fr5);
        wrf32(sp + 0x30, fr8);

        args.r[0] = sp + 0x3c;
        args.r[1] = sp + 0x30;
        args.r[2] = sp + 0x34;
        args.r[3] = sp + 0x30;
        tc_call(0x8c061318u, &args);

        fr3 = rdf32(sp + 8);
        fr2 = rdf32(sp + 0xc);
        if (fr3 > fr2) {
            fr1 = rdf32(sp + 4);
            fr5 = rdf32(sp + 0x3c);
            fr7 = fr2;
            fr7 = fr7 * fr1;
            fr6 = rdf32(sp + 0x40);
            fr4 = rdf32(sp + 0x44);
            fr6 = fr6 * fr7;
            fr4 = fr4 * fr7;
            fr5 = fr5 * fr7;
            wrf32(param_2 + 8, fr4);
            wrf32(param_2 + 4, fr6);
            wrf32(param_2, fr5);
        } else {
            fr5 = rdf32(sp + 0x3c);
            fr1 = rdf32(sp);
            fr7 = fr3;
            fr6 = rdf32(sp + 0x40);
            fr7 = fr7 * fr1;
            fr4 = rdf32(sp + 0x44);
            fr4 = fr4 * fr7;
            fr6 = fr6 * fr7;
            fr5 = fr5 * fr7;
            wrf32(param_2 + 8, fr4);
            wrf32(param_2 + 4, fr6);
            wrf32(param_2, fr5);
        }
    }
}
