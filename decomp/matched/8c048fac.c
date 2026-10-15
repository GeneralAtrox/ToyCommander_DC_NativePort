#include "tc_rt.h"

void fn_8c048fac(s32 param_2, s32 param_3)
{
    /* r15 is 0x8cffe000 at entry; 7 register pushes (0x1c) and add #-0x5c give the frame base */
    u32 sp = 0x8cffe000u - 0x78u;
    u32 base = (u32)param_2;
    u32 obj = (u32)param_3;
    u32 pf = obj + 0x24u;
    u32 r10;
    u32 r12 = 0;
    u32 r13;
    u32 flags;
    s32 ftrc;
    TcArgs a = { { 0 }, { 0 }, { 0 } };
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

    if (rdf32(pf + 0x8u) > rdf32(pf + 0xcu)) {
        return;
    }

    r10 = rd32(base + 0x108u);
    if ((s32)rd32(rd32(base + 0x100u)) >= 5) {
        r13 = rd32(base + 0x108u);
        if ((rd32(r13 + 0x30u) & 1u) != 0) {
            r12 = 1;
            wr32(r13 + 0x30u, rd32(r13 + 0x30u) & 0xfffffffeu);
        }

        a.r[0] = r10 + 0x24u;
        a.r[1] = sp + 0x38u;
        a.r[2] = obj + 0x24u;
        tc_call(0x8c042d16u, &a);

        if (r12 != 0 && rd32(r13 + 0x34u) != 0 && (rd8(r13 + 0x30u) & 1u) != 1u) {
            a.r[0] = sp + 0x2cu;
            a.r[1] = r13;
            a.r[2] = rd32(r13 + 0x34u) + 0xcu;
            tc_call(0x8c062d38u, &a);

            fr6 = rdf32(r13 + 0x24u);
            fr9 = rdf32(sp + 0x2cu);
            fr7 = rdf32(r13 + 0x28u);
            fr8 = rdf32(sp + 0x30u);
            fr6 = fr6 + fr9;
            fr5 = rdf32(r13 + 0x2cu);
            fr4 = rdf32(sp + 0x34u);
            fr7 = fr7 + fr8;
            fr5 = fr5 + fr4;
            wrf32(r13 + 0x2cu, fr5);
            wrf32(r13 + 0x28u, fr7);
            wrf32(r13 + 0x24u, fr6);
            wr32(r13 + 0x30u, rd32(r13 + 0x30u) | 1u);
        }
    } else {
        a.r[0] = r10 + 0x24u;
        a.r[1] = sp + 0x38u;
        a.r[2] = obj + 0x24u;
        tc_call(0x8c042d16u, &a);
    }

    flags = rd32(obj + 0x4u);
    if ((flags & 0x2u) != 0) {
        fr3 = rdf32(pf + 0xcu);
        fr4 = rdf32(pf + 0x8u);
        fr4 = fr4 / fr3;
        a.r[0] = r10;
        a.r[1] = pf + 0x84u;
        a.r[2] = pf + 0xb4u;
        a.fr[0] = fr4;
        tc_call(0x8c063f34u, &a);
    } else if ((flags & 0x8u) != 0) {
        fr6 = rdf32(sp + 0x58u);
        fr4 = rdf32(sp + 0x4cu);
        fr5 = rdf32(sp + 0x40u);
        wrf32(sp + 0x34u, fr6);
        wrf32(sp + 0x30u, fr4);
        wrf32(sp + 0x2cu, fr5);
        fr3 = rdf32(pf + 0xcu);
        fr2 = rdf32(pf + 0x8u);
        fr2 = fr2 / fr3;
        wrf32(sp + 0x4u, fr2);
        fr3 = rdf32(pf + 0x10u);
        wrf32(sp, fr3);
        fr0 = rdf32(pf + 0x14u);
        fr1 = rdf32(sp);
        fr0 = fr0 - fr3;
        fr3 = rdf32(0x8c049104u);
        fr1 = fr1 * fr3;
        fr1 = fr0 * fr2 + fr1;
        ftrc = sh4_ftrc(fr1);
        a.r[0] = sp + 0x8u;
        a.r[1] = sp + 0x2cu;
        a.r[2] = (u32)ftrc;
        tc_call(0x8c0630aeu, &a);
        a.r[0] = r10;
        a.r[1] = sp + 0x8u;
        a.r[2] = sp + 0x38u;
        tc_call(0x8c06161cu, &a);
    } else if ((flags & 0x10u) == 0) {
        a.r[0] = r10;
        a.r[1] = sp + 0x38u;
        tc_call(0x8c062e1eu, &a);
    }

    if ((s32)rd32(rd32(base + 0x100u)) >= 7) {
        r13 = rd32(base + 0x108u) + 0x54u;
        a.r[0] = r10;
        tc_call(0x8c0635aau, &a);
        a.r[0] = r10;
        a.fr[0] = rdf32(pf + 0x4u);
        tc_call(0x8c0635e0u, &a);
        a.r[0] = r13 + 0x54u;
        tc_call(0x8c0635b8u, &a);
        wrf32(r13 + 0x6cu, 0.0f);
        wrf32(r13 + 0x74u, 0.0f);
        wrf32(r13 + 0x70u, 0.0f);
    }
}
