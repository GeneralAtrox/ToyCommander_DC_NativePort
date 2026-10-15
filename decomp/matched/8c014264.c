#include "tc_rt.h"

void fn_8c014264(s32 param_r4, s32 param_r5, f32 param_fr5, f32 param_fr6)
{
    u32 r2;
    u32 r3;
    u32 r4 = (u32)param_r4;
    u32 r5 = (u32)param_r5;
    u32 r6;
    u32 r0;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5 = param_fr5;
    f32 fr6 = param_fr6;
    f32 fr7;

    r6 = rd32(r4 + 0x34u);
    fr3 = rdf32(0x8c014380u);
    fr4 = rdf32(r4 + 0xd8u);
    r3 = rd32(r6 + 0x4u);
    fr7 = rdf32(0x8c014384u);
    r6 = r6 + r3;
    r0 = rd8(r6);
    fr4 = fr4 * fr3;

    if (r0 == 0) {
        r6 = r6 + 0x4u;
        fr6 = rdf32(r6 + 0x40u);
        fr5 = rdf32(r6 + 0x48u);
        fr6 = fr6 * fr7;
        fr5 = fr5 * fr7;
    } else if (r0 == 1) {
        r6 = r6 + 0x4u;
        fr5 = rdf32(r6 + 0xcu);
        fr5 = fr5 * fr7;
        fr6 = fr5;
    }

    fr3 = fr5;
    fr3 = fr3 * fr5;
    fr0 = fr6;
    fr3 = fr0 * fr6 + fr3;
    fr2 = rdf32(r5 + 0x2c8u);
    fr2 = fr2 * fr3;
    fr3 = rdf32(0x8c014388u);
    fr2 = fr2 * fr4;
    fr2 = fr2 * fr3;
    wrf32(r4 + 0x124u, fr2);

    fr2 = rdf32(r5 + 0x2c4u);
    fr2 = fr2 * fr4;
    wrf32(r4 + 0x11cu, fr2);

    fr2 = rdf32(r5 + 0x2c4u);
    fr1 = rdf32(r5 + 0x2ccu);
    fr1 = fr1 * fr2;
    fr1 = fr1 * fr4;
    wrf32(r4 + 0x128u, fr1);

    fr2 = rdf32(r5 + 0x2c4u);
    fr1 = rdf32(r5 + 0x2d0u);
    fr1 = fr1 * fr2;
    fr1 = fr1 * fr4;
    r2 = 0u;
    r3 = 0x8c01421eu;
    wrf32(r4 + 0x12cu, fr1);

    fr2 = rdf32(r5 + 0x2c4u);
    fr1 = rdf32(r5 + 0x2d4u);
    fr1 = fr1 * fr2;
    fr1 = fr1 * fr4;
    wrf32(r4 + 0x130u, fr1);

    fr2 = rdf32(r5 + 0x2d8u);
    wrf32(r4 + 0x134u, fr2);

    wr32(r4 + 0xe0u, r3);
    wr32(r4 + 0xe4u, r2);
}
