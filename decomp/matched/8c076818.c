#include "tc_rt.h"

void fn_8c076818(s32 param_4)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r12 = 0, r13 = 0, r15 = 0, pr = 0, fpul = 0;
    f32 fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_4;
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r12; (void)r13; (void)r15; (void)pr; (void)fpul; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8;
    /* 8c076818  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c07681a  mov r4,r13 */
    r13 = r4;
    /* 8c07681c  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c07681e  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c076820  mov.l @(16,r13),r3 */
    /* 8c076822  cmp/pz r3 */
    /* 8c076824  bf 0x8c0768b8 */
    if ((s32)rd32(r4 + 16u) >= 0) {
        /* 8c076826  mov.l @(0x8c076908),r3 */
        /* 8c076828  mov.l @(16,r13),r5 */
        r5 = rd32(r13 + 16u);
        /* 8c07682a  jsr @r3; 8c07682c  mov r13,r4 */
        r4 = r13;
        sh4_set_r(13, r13);
        a.r[0] = r13;
        a.r[1] = r5;
        a.r[2] = 0;
        a.r[3] = 0;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.fr[2] = 0;
        a.fr[3] = 0;
        a.fr[4] = 0;
        r0 = tc_call(0x8c077098u, &a);
        /* 8c07682e  mov r0,r13 */
        r13 = r0;
        /* 8c076830  tst r13,r13 */
        /* 8c076832  bt 0x8c0768b8 */
        if (r0 != 0) {
            /* 8c076834  mov.l @(0x8c076914),r3 */
            /* 8c076836  mova @(0x8c076910),r0 */
            /* 8c076838  mov.l @(0x8c07690c),r12 */
            r12 = 0x8c0a77a0u;
            /* 8c07683a  fmov.s @r3,fr3 */
            /* 8c07683c  fmov.s @r12,fr2 */
            /* 8c07683e  fmov.s @r0,fr0 */
            /* 8c076840  mov.l @(0x8c07691c),r2 */
            /* 8c076842  fmac fr0,fr3,fr2 */
            fr2 = sh4_fmac(rdf32(0x8c076910u), rdf32(0x8c0ad6b4u), rdf32(0x8c0a77a0u));
            /* 8c076844  mov.l @(0x8c076918),r4 */
            /* 8c076846  jsr @r2; 8c076848  fmov.s fr2,@r12 */
            wrf32(r12, fr2);
            sh4_set_r(12, r12); sh4_set_r(13, r13);
            a.r[0] = 0x8c0fc51cu;
            a.r[1] = 0;
            a.r[2] = 0;
            a.r[3] = 0;
            a.fr[0] = 0;
            a.fr[1] = 0;
            a.fr[2] = 0;
            a.fr[3] = 0;
            a.fr[4] = 0;
            r0 = tc_call(0x8c0553fcu, &a);
            /* 8c07684a  mov.l @(0x8c076920),r4 */
            r4 = 0x8c0fc430u;
            /* 8c07684c  mov #4,r0 */
            /* 8c07684e  fldi1 fr4 */
            fr4 = 1.0f;
            /* 8c076850  fmov.s @(r0,r4),fr6 */
            fr6 = rdf32(0x8c0fc434u);
            /* 8c076852  fneg fr4 */
            fr4 = -fr4;
            /* 8c076854  fadd fr4,fr6 */
            fr6 = fr6 + fr4;
            /* 8c076856  fmov.s @r4,fr5 */
            fr5 = rdf32(0x8c0fc430u);
            /* 8c076858  mov.l @(0x8c07692c),r1 */
            r1 = 0x8c110e04u;
            /* 8c07685a  fadd fr4,fr5 */
            fr5 = fr5 + fr4;
            /* 8c07685c  mov.l @(0x8c076924),r3 */
            r3 = 0x8c110dfcu;
            /* 8c07685e  fldi0 fr4 */
            fr4 = 0.0f;
            /* 8c076860  fmov fr6,fr3 */
            /* 8c076862  ftrc fr3,fpul */
            fpul = (u32)sh4_ftrc(fr6);
            /* 8c076864  fmov fr4,fr7 */
            fr7 = fr4;
            /* 8c076866  mov.l @(0x8c076928),r2 */
            r2 = 0x8c110e00u;
            /* 8c076868  mov.l @(0x8c076934),r0 */
            /* 8c07686a  sts fpul,r7 */
            r7 = fpul;
            /* 8c07686c  fmov.s fr7,@r3 */
            wrf32(r3, fr7);
            /* 8c07686e  fmov.s fr7,@r2 */
            wrf32(r2, fr7);
            /* 8c076870  fmov.s fr5,@r1 */
            wrf32(r1, fr5);
            /* 8c076872  mov.l @(0x8c076930),r3 */
            r3 = 0x8c110e08u;
            /* 8c076874  fmov.s fr6,@r3 */
            wrf32(r3, fr6);
            /* 8c076876  fmov.s @r1,fr3 */
            /* 8c076878  mov.l @(0x8c076928),r1 */
            /* 8c07687a  ftrc fr3,fpul */
            fpul = (u32)sh4_ftrc(rdf32(0x8c110e04u));
            /* 8c07687c  mov.l @r0,r2 */
            r2 = rd32(0x8c110df8u);
            /* 8c07687e  fmov.s @r1,fr3 */
            fr3 = rdf32(0x8c110e00u);
            /* 8c076880  mov.l @(0x8c076924),r1 */
            /* 8c076882  sts fpul,r6 */
            r6 = fpul;
            /* 8c076884  ftrc fr3,fpul */
            fpul = (u32)sh4_ftrc(fr3);
            /* 8c076886  fmov.s @r1,fr3 */
            fr3 = rdf32(0x8c110dfcu);
            /* 8c076888  sts fpul,r5 */
            r5 = fpul;
            /* 8c07688a  ftrc fr3,fpul */
            fpul = (u32)sh4_ftrc(fr3);
            /* 8c07688c  jsr @r2; 8c07688e  sts fpul,r4 */
            r4 = fpul;
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            a.fr[2] = fr6;
            a.fr[3] = fr7;
            a.fr[4] = fr8;
            r0 = tc_call(r2, &a);
            r13 = sh4_r(13);
            /* 8c076890  mov #12,r0 */
            /* 8c076892  fmov.s @r13,fr4 */
            fr4 = rdf32(r13);
            /* 8c076894  fmov.s @(r0,r13),fr7 */
            fr7 = rdf32(r13 + 0xcu);
            /* 8c076896  mov #8,r0 */
            /* 8c076898  fmov.s @(r0,r13),fr6 */
            fr6 = rdf32(r13 + 0x8u);
            /* 8c07689a  mov #4,r0 */
            /* 8c07689c  mov.l @(0x8c076940),r3 */
            /* 8c07689e  mov.l @(0x8c076938),r4 */
            /* 8c0768a0  fmov.s @(r0,r13),fr5 */
            fr5 = rdf32(r13 + 0x4u);
            /* 8c0768a2  mova @(0x8c07693c),r0 */
            r0 = 0x8c07693cu;
            /* 8c0768a4  jsr @r3; 8c0768a6  fmov.s @r0,fr8 */
            fr8 = rdf32(r0);
            a.r[0] = 0xff000000u;
            a.r[1] = 0;
            a.r[2] = 0;
            a.r[3] = 0;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            a.fr[2] = fr6;
            a.fr[3] = fr7;
            a.fr[4] = fr8;
            r0 = tc_call(0x8c073e28u, &a);
            r12 = sh4_r(12); r13 = sh4_r(13);
            /* 8c0768a8  mov.l @(0x8c076914),r3 */
            /* 8c0768aa  mova @(0x8c076910),r0 */
            /* 8c0768ac  fmov.s @r0,fr3 */
            /* 8c0768ae  fmov.s @r3,fr2 */
            /* 8c0768b0  fmov.s @r12,fr1 */
            /* 8c0768b2  fmul fr3,fr2 */
            /* 8c0768b4  fsub fr2,fr1 */
            fr1 = rdf32(r12) - (rdf32(0x8c0ad6b4u) * rdf32(0x8c076910u));
            /* 8c0768b6  fmov.s fr1,@r12 */
            wrf32(r12, fr1);
        }
    }
    /* 8c0768b8  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c0768ba  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c0768bc  rts; 8c0768be  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
