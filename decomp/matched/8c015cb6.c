#include "tc_rt.h"

void fn_8c015cb6(s32 param_r4, s32 param_r5, f32 param_fr4, f32 param_fr5)
{
    TcArgs a = { { 0, 0, 0, 0 }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0, 0, 0, 0, 0, 0, 0, 0 } };
    u32 r4 = (u32)param_r4;
    u32 r5 = (u32)param_r5;
    u32 r12 = (u32)param_r5;
    u32 r13;
    u32 r1;
    u32 r2;
    u32 r3;
    u32 ret;
    /* Stack slots of the original: @r15+0 (fr5), +4 (fr4), +8, +12, +16. */
    f32 sp0 = param_fr5;
    f32 sp4 = param_fr4;
    f32 sp8;
    f32 sp12;
    f32 sp16;
    f32 fr2;
    f32 fr3;
    f32 fr5;
    f32 fr6;

    r13 = rd32(r4 + 0x10c);
    fr3 = rdf32(0x8c015d2c);
    sp8 = sp4 + fr3;
    r3 = rd32(r12 + 8);
    if ((s32)r3 > 0) {
        r1 = rd32(r13 + 0x220);
        if ((s32)r1 > 0) {
            r2 = rd32(r13 + 0x224);
            r3 = rd32(r13 + 0x220);
            fr2 = (f32)(s32)r2 / (f32)(s32)r3;
        } else {
            fr2 = 0.0f;
        }
        sp12 = fr2;
        fr3 = rdf32(0x8c015e28);
        if (!(fr3 > fr2) || (rd32(0x8c0a76c4) & 0x200u) != 0) {
            r4 = rd32(r12 + 8);
            a.r[0] = r4;
            ret = tc_call(0x8c040e98, &a);
            r5 = ret;
            if (r5 != 0) {
                r4 = 0x8c0c6c4c;
                fr6 = rdf32(0x8c015e34);
                a.r[0] = r4;
                a.r[1] = r5;
                a.fr[0] = sp4;
                a.fr[1] = sp0;
                a.fr[2] = fr6;
                tc_call(0x8c015644, &a);
            }
        }
        fr5 = sp0;
        fr6 = sp12;
        fr3 = rdf32(0x8c015e3c);
        fr5 = fr5 + fr3;
        a.r[0] = r4;
        a.r[1] = r5;
        a.fr[0] = sp8;
        a.fr[1] = fr5;
        a.fr[2] = fr6;
        tc_call(0x8c015c18, &a);
    }

    r2 = rd32(r12 + 0xc);
    if ((s32)r2 <= 0) {
        return;
    }
    r1 = rd32(r13 + 0xfc);
    if ((s32)r1 > 0) {
        r2 = rd32(r13 + 0x100);
        r3 = rd32(r13 + 0xfc);
        fr3 = (f32)(s32)r2 / (f32)(s32)r3;
    } else {
        fr3 = 0.0f;
    }
    sp16 = fr3;
    fr3 = rdf32(0x8c015e28);
    fr2 = sp16;
    if (!(fr3 > fr2) || (rd32(0x8c0a76c4) & 0x200u) != 0) {
        r4 = rd32(r12 + 0xc);
        a.r[0] = r4;
        ret = tc_call(0x8c040e98, &a);
        r5 = ret;
        if (r5 != 0) {
            fr6 = rdf32(0x8c015e34);
            fr3 = rdf32(0x8c015e40);
            fr5 = sp0 + fr3;
            r4 = 0x8c0c6c0c;
            a.r[0] = r4;
            a.r[1] = r5;
            a.fr[0] = sp4;
            a.fr[1] = fr5;
            a.fr[2] = fr6;
            tc_call(0x8c015644, &a);
        }
    }
    fr5 = sp0;
    fr6 = sp16;
    fr3 = rdf32(0x8c015e48);
    fr5 = fr5 + fr3;
    a.r[0] = r4;
    a.r[1] = r5;
    a.fr[0] = sp8;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    tc_call(0x8c015c18, &a);
    return;
}
