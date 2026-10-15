#include "tc_rt.h"

void fn_8c01a9c8(s32 param_r4, s32 param_r5, f32 param_fr5, f32 param_fr6)
{
    u32 r0;
    u32 r3;
    u32 r4 = (u32)param_r4;
    u32 r5 = (u32)param_r5;
    u32 r6;
    f32 fr0;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;

    r6 = rd32(r4 + 0x34u);
    fr3 = rdf32(0x8c01aad0u);
    r0 = (u32)rd16(0x8c01aaa8u);
    r3 = rd32(r6 + 0x4u);
    fr4 = rdf32(r4 + r0);
    fr7 = rdf32(0x8c01aad4u);
    r6 = r6 + r3;
    r0 = rd8(r6);
    fr4 = fr4 * fr3;
    if (r0 == 0u) {
        r6 = r6 + 0x4u;
        fr5 = rdf32(r6 + 0x40u);
        fr6 = rdf32(r6 + 0x44u);
        fr5 = fr5 * fr7;
        fr6 = fr6 * fr7;
    } else if (r0 == 1u) {
        r6 = r6 + 0x4u;
        fr6 = rdf32(r6 + 0xcu);
        fr6 = fr6 * fr7;
        fr5 = fr6;
    } else {
        fr5 = param_fr5;
        fr6 = param_fr6;
    }

    fr3 = fr6;
    fr3 = fr3 * fr6;
    fr0 = fr5;
    fr3 = fr0 * fr5 + fr3;

    r0 = (u32)rd16(0x8c01aaaau);
    fr2 = rdf32(r5 + r0);
    r0 = (u32)rd16(0x8c01aaacu);
    fr2 = fr2 * fr3;
    fr2 = fr2 * fr4;
    wrf32(r4 + r0, fr2);

    fr3 = rdf32(0x8c01aad8u);
    r0 = (u32)rd16(0x8c01aaaeu);
    fr4 = fr4 * fr3;
    wrf32(r4 + r0, fr4);

    r0 = (u32)rd16(0x8c01aab0u);
    fr2 = rdf32(r5 + r0);
    r0 = (u32)rd16(0x8c01aab2u);
    fr2 = fr2 * fr4;
    wrf32(r4 + r0, fr2);

    r0 = (u32)rd16(0x8c01aab4u);
    fr2 = rdf32(r5 + r0);
    r0 = (u32)rd16(0x8c01aab6u);
    fr2 = fr2 * fr4;
    wrf32(r4 + r0, fr2);

    r0 = (u32)rd16(0x8c01aab8u);
    fr2 = rdf32(r5 + r0);
    r0 = (u32)rd16(0x8c01aabau);
    fr2 = fr2 * fr4;
    wrf32(r4 + r0, fr2);

    r0 = (u32)rd16(0x8c01aabcu);
    fr2 = rdf32(r5 + r0);
    fr2 = fr2 * fr4;
    r0 = (u32)rd16(0x8c01aabeu);
    r3 = rd32(0x8c01aadcu);
    wrf32(r4 + r0, fr2);

    r0 = r0 - 0x50u;
    wr32(r4 + r0, r3);
    r0 = r0 + 0x4u;
    wr32(r4 + r0, 0u);
}
