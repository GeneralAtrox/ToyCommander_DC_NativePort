#include "tc_rt.h"

void fn_8c02c4c8(u32 param_r4, s32 param_r5, u32 param_r6, s32 param_r7, f32 param_fr4, f32 param_fr5, f32 param_fr6)
{
    TcArgs a = {{0}, {0}, {0}, {0}};
    u32 sp = 0x8cffe000u;
    u32 fp = sp - 60u;
    u32 r6 = 0u;
    u32 r10 = 0u;
    u32 r11 = 0u;
    u32 r12 = 0u;
    u32 r13 = 0u;
    f32 fr0 = 0.0f;
    f32 fr1 = 0.0f;
    f32 fr2 = 0.0f;
    f32 fr3 = 0.0f;
    f32 fr4 = 0.0f;
    f32 fr5 = 0.0f;
    f32 fr6 = 0.0f;
    f32 fr7 = 0.0f;
    f32 fr8 = 0.0f;

    /* mov.l r13,r12,r11,r10,r9 @-r15; sts.l PR,@-r15 (PR is not visible from C, so that slot is not written) */
    wr32(sp - 4u, sh4_r(13));
    wr32(sp - 8u, sh4_r(12));
    wr32(sp - 12u, sh4_r(11));
    wr32(sp - 16u, sh4_r(10));
    wr32(sp - 20u, sh4_r(9));

    fr3 = 0.0f;
    wrf32(fp + 0x08u, param_fr4);
    wrf32(fp + 0x04u, param_fr5);
    r10 = 0x8c0cd33cu;
    r11 = (u32)param_r5;
    wr32(fp + 0x18u, param_r4);
    wr32(fp + 0x14u, param_r6);
    r6 = 0xffffffffu;
    wrf32(fp + 0x10u, param_fr6);
    wr32(fp + 0x1cu, (u32)param_r7);
    wrf32(fp + 0x00u, fr3);
    fr8 = rdf32(0x8c02c62cu);
    fr3 = rdf32(0x8c02c630u);
    fr2 = rdf32(fp + 0x10u);
    fr2 = fr2 * fr3;
    wrf32(fp + 0x0cu, fr2);
    fr1 = rdf32(fp + 0x04u);
    fr6 = rdf32(fp + 0x08u);
    fr7 = fr2;
    fr7 = fr7 + fr1;
    fr6 = fr6 - fr2;
    fr5 = fr1;
    fr4 = rdf32(fp + 0x08u);
    a.r[0] = r10;
    a.r[1] = rd32(r10 + 0x10u);
    a.r[2] = r6;
    a.r[3] = 0u;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    a.fr[4] = fr8;
    sh4_set_r(14, sh4_r(14));
    tc_call(0x8c029308u, &a);

    fr3 = rdf32(fp + 0x0cu);
    fr2 = rdf32(fp + 0x08u);
    fr2 = fr2 - fr3;
    fr5 = 0.0f;
    fr6 = 0.0f;
    wrf32(fp + 0x08u, fr2);
    fr4 = rdf32(fp + 0x10u);
    a.r[0] = rd32(0x8c0a5a64u);
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    tc_call(0x8c052568u, &a);

    r12 = 0u;
    r13 = rd32(fp + 0x14u);
    if ((s32)r11 > 0) {
        do {
            a.r[0] = rd32(r13);
            fr0 = tc_callf(0x8c052e5au, &a);
            fr3 = rdf32(fp);
            fr4 = fr0;
            r12 = r12 + 1u;
            if (fr4 > fr3) {
                wrf32(fp, fr4);
            }
            r13 = r13 + 4u;
        } while ((s32)r12 < (s32)r11);
    }

    fr3 = rdf32(0x8c02c644u);
    fr2 = rdf32(fp + 0x10u);
    fr1 = rdf32(fp + 0x08u);
    fr2 = fr2 * fr3;
    r6 = 0xffffffffu;
    fr1 = fr1 - fr2;
    fr2 = rdf32(fp);
    fr1 = fr1 - fr2;
    fr4 = fr1;
    wrf32(fp, fr1);
    fr8 = rdf32(0x8c02c62cu);
    fr2 = rdf32(fp + 0x04u);
    fr7 = rdf32(fp + 0x0cu);
    fr3 = rdf32(fp + 0x0cu);
    fr7 = fr7 + fr2;
    fr4 = fr4 - fr3;
    fr5 = fr2;
    fr6 = fr1;
    a.r[0] = r10;
    a.r[1] = rd32(r10 + 0x10u);
    a.r[2] = r6;
    a.r[3] = 0u;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    a.fr[4] = fr8;
    sh4_set_r(14, sh4_r(14));
    tc_call(0x8c029308u, &a);

    fr2 = rdf32(fp);
    fr0 = rdf32(0x8c02c648u);
    fr3 = rdf32(fp + 0x10u);
    fr2 = fr0 * fr3 + fr2;
    fr0 = fr2;
    wrf32(fp, fr2);
    fr3 = rdf32(fp + 0x08u);
    fr3 = fr3 - fr0;
    fr2 = fr3;
    fr3 = fr0;
    fr0 = rdf32(0x8c02c64cu);
    fr3 = fr0 * fr2 + fr3;
    wrf32(fp + 0x20u, fr3);
    fr3 = rdf32(0x8c02c650u);
    fr2 = rdf32(fp + 0x04u);
    fr2 = fr2 + fr3;
    wrf32(fp + 0x04u, fr2);
    a.r[0] = rd32(0x8c0a5a64u);
    a.r[1] = 0xffff6600u;
    tc_call(0x8c0286eeu, &a);

    r6 = rd32(fp + 0x18u);
    r6 = rd32(r6);
    r6 = r6 << 2;
    r6 = rd32(rd32(fp + 0x14u) + r6);
    fr6 = rdf32(0x8c02c62cu);
    fr5 = rdf32(fp + 0x04u);
    fr4 = rdf32(fp + 0x20u);
    a.r[0] = 0u;
    a.r[1] = 1u;
    a.r[2] = r6;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    tc_call(0x8c052c78u, &a);

    if (rd32(0x8c0a5a78u) == rd32(fp + 0x1cu)) {
        wr32(0x8c0d2220u, r11);
        wr32(0x8c0d221cu, rd32(fp + 0x18u));
        wr32(0x8c0a5a6cu, rd32(0x8c0a5a6cu) | 0x400u);
    }
}
