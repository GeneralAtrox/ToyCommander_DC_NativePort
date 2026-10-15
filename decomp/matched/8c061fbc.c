#include "tc_rt.h"

u32 fn_8c061fbc(f32 param_1, f32 param_2, u32 param_3, u32 param_4, s32 param_5)
{
    u32 r0 = 0;
    u32 r1 = 0;
    u32 r2 = 0;
    u32 r3 = 0;
    u32 r4 = 0;
    u32 r5 = 0;
    u32 r6 = 0;
    u32 r7 = 0;
    f32 fr0 = 0.0f;
    f32 fr1 = 0.0f;
    f32 fr2 = 0.0f;
    f32 fr3 = 0.0f;
    f32 fr4 = 0.0f;
    f32 fr5 = 0.0f;
    f32 fr6 = 0.0f;
    f32 fr7 = 0.0f;
    f32 fr8 = 0.0f;
    f32 fr9 = 0.0f;
    f32 fr10 = 0.0f;
    f32 fr11 = 0.0f;
    f32 fr14 = 0.0f;
    f32 fr15 = 0.0f;
    f32 fv0[4];
    f32 fv4[4];
    f32 fv8[4];
    int t = 0;

    r6 = (u32)param_5;
    if (r6 == 0) {
        return 1;
    }

    r7 = 1;

    fr15 = rdf32(0x8c0fd5fc);
    fr4 = rdf32(0x8c0fd604);
    fr9 = rdf32(0x8c0fd608);
    fr6 = rdf32(0x8c0fd5f0);
    fr10 = rdf32(0x8c0fd5f4);

    r5 = param_4;
    r3 = 1;
    r2 = r5 + 8;
    r0 = param_3;
    fr4 = -fr4;
    fr3 = 0.0f;
    fr9 = -fr9;
    fr5 = 0.0f;
    fr8 = 0.0f;
    r4 = param_3 - 12;
    r1 = 0xFFFFFFFFu;
    fr7 = param_1;
    fr11 = param_2;

    do {
        fr2 = rdf32(r2);
        r4 = r4 + 28;
        fr14 = 1.0f;
        r2 = r2 + 12;
        fr14 = fr14 / fr2;
        fr0 = rdf32(r5);
        r5 = r5 + 4;
        t = (fr2 > fr15);
        fr1 = rdf32(r5);
        r5 = r5 + 4;
        r5 = r5 + 4;

        fv0[0] = fr0;
        fv0[1] = fr1;
        fv0[2] = fr2;
        fv0[3] = fr3;
        fv8[0] = fr8;
        fv8[1] = fr9;
        fv8[2] = fr10;
        fv8[3] = fr11;
        fr11 = sh4_fipr(fv0, fv8);

        wrf32(r0, fr2);

        fv4[0] = fr4;
        fv4[1] = fr5;
        fv4[2] = fr6;
        fv4[3] = fr7;
        fr7 = sh4_fipr(fv0, fv4);

        r0 = r0 + 16;
        r4 = r4 - 4;
        wr32(r4, r1);
        r7 = r7 & r3;
        r3 = 0;

        if (t) {
            fr11 = fr11 * fr14;
            wrf32(r4, fr14);
            fr7 = fr7 * fr14;
            r3 = 1;
        }

        r6 = r6 - 1;
        r4 = r4 - 4;
        wrf32(r4, fr11);
        r4 = r4 - 4;
        wrf32(r4, fr7);
    } while (r6 != 0);

    r7 = r7 & r3;
    return r7;
}
