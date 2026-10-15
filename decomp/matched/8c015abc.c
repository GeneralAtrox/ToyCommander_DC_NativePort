#include "tc_rt.h"

void fn_8c015abc(s32 param_r4, u32 param_r5, f32 param_fr4, f32 param_fr5)
{
    /* r15 after the prologue: entry r15 (0x8cffe000) minus 4 pushed words and 0x14 of locals */
    u32 frame = 0x8cffe000u - 0x24u;
    u32 r4 = (u32)param_r4;
    u32 r13 = param_r5;
    u32 r12;
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r5;
    u32 ra;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;

    wrf32(frame + 0x4u, param_fr4);
    wrf32(frame, param_fr5);
    r3 = rd32(r13);
    r12 = rd32(r4 + 0x10cu);

    if ((s32)r3 > 0) {
        TcArgs a = { { 0 }, { 0 }, { 0 } };
        a.r[0] = rd32(r13);
        r5 = tc_call(0x8c040e98u, &a);
        {
            TcArgs b = { { 0 }, { 0 }, { 0 } };
            b.r[0] = 0x8c0c6c0cu;
            b.r[1] = r5;
            b.fr[0] = rdf32(frame + 0x4u);
            b.fr[1] = rdf32(frame);
            b.fr[2] = rdf32(0x8c015bb4u);
            tc_call(0x8c015644u, &b);
        }
    }

    /* fldi0 fr4 sits in the delay slot of bf/s, so fr4 is 0.0 on both paths */
    r2 = rd32(r12 + 0x220u);
    fr4 = 0.0f;
    if ((s32)r2 > 0) {
        r1 = rd32(r12 + 0x224u);
        r3 = rd32(r12 + 0x220u);
        fr3 = (f32)(s32)r1;
        fr2 = (f32)(s32)r3;
        fr3 = fr3 / fr2;
        wrf32(frame + 0x10u, fr3);
    } else {
        wrf32(frame + 0x10u, fr4);
    }

    r3 = rd32(r12 + 0xfcu);
    if ((s32)r3 > 0) {
        r1 = rd32(r12 + 0x100u);
        r3 = rd32(r12 + 0xfcu);
        fr3 = (f32)(s32)r1;
        fr2 = (f32)(s32)r3;
        fr3 = fr3 / fr2;
        wrf32(frame + 0xcu, fr3);
    } else {
        wrf32(frame + 0xcu, fr4);
    }

    fr3 = rdf32(0x8c015bbcu);
    fr2 = rdf32(frame + 0x4u);
    fr2 = fr2 + fr3;
    wrf32(frame + 0x8u, fr2);

    r3 = rd32(r13 + 0x4u);
    if ((s32)r3 > 0) {
        fr2 = rdf32(0x8c015bc0u);
        fr1 = rdf32(frame + 0x10u);
        if (fr2 > fr1 && (rd32(0x8c0a76c4u) & 0x200u) != 0) {
            ra = rd32(r13 + 0x8u);
        } else {
            ra = rd32(r13 + 0x4u);
        }
        {
            TcArgs a = { { 0 }, { 0 }, { 0 } };
            a.r[0] = ra;
            r5 = tc_call(0x8c040e98u, &a);
        }
        fr6 = rdf32(0x8c015bc8u);
        fr5 = rdf32(frame);
        fr3 = rdf32(0x8c015bccu);
        fr5 = fr5 + fr3;
        {
            TcArgs b = { { 0 }, { 0 }, { 0 } };
            b.r[0] = 0x8c0c6c0cu;
            b.r[1] = r5;
            b.fr[0] = rdf32(frame + 0x8u);
            b.fr[1] = fr5;
            b.fr[2] = fr6;
            tc_call(0x8c015644u, &b);
        }
    }

    r2 = rd32(r13 + 0xcu);
    if ((s32)r2 > 0) {
        fr3 = rdf32(0x8c015bc0u);
        fr2 = rdf32(frame + 0xcu);
        if (fr3 > fr2 && (rd32(0x8c0a76c4u) & 0x200u) != 0) {
            ra = rd32(r13 + 0x10u);
        } else {
            ra = rd32(r13 + 0xcu);
        }
        {
            TcArgs a = { { 0 }, { 0 }, { 0 } };
            a.r[0] = ra;
            r5 = tc_call(0x8c040e98u, &a);
        }
        fr6 = rdf32(0x8c015d00u);
        fr5 = rdf32(frame);
        fr3 = rdf32(0x8c015d04u);
        fr5 = fr5 + fr3;
        {
            TcArgs b = { { 0 }, { 0 }, { 0 } };
            b.r[0] = 0x8c0c6c0cu;
            b.r[1] = r5;
            b.fr[0] = rdf32(frame + 0x8u);
            b.fr[1] = fr5;
            b.fr[2] = fr6;
            tc_call(0x8c015644u, &b);
        }
    }

    fr3 = rdf32(0x8c015d0cu);
    wrf32(0x8c0a77a0u, fr3);
    fr7 = rdf32(frame + 0xcu);
    fr5 = rdf32(frame);
    fr6 = rdf32(frame + 0x10u);
    fr4 = rdf32(frame + 0x4u);
    {
        TcArgs c = { { 0 }, { 0 }, { 0 } };
        c.fr[0] = fr4;
        c.fr[1] = fr5;
        c.fr[2] = fr6;
        c.fr[3] = fr7;
        tc_call(0x8c015a0au, &c);
    }
    fr3 = rdf32(0x8c015d14u);
    wrf32(0x8c0a77a0u, fr3);
}
