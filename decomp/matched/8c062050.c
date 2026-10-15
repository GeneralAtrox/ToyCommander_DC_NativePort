#include "tc_rt.h"

u32 fn_8c062050(u32 param_1, u32 param_2, u32 param_3, s32 param_4)
{
    f32 fr[16] = {0};
    u32 r4, r5, r6, r7, r8, r9, r15;
    const u32 r0 = 0xfffffff4u; /* mov #-0xc,r0; r0 is not changed inside the loop */
    int t;
    int at_d0;

    fr[5] = 0.0f;
    if (param_4 == 0) {
        return 1;
    }
    r7 = (u32)param_4;

    /* 8c06205c: push fr14, r8, r9, r4, r5, r6 */
    r15 = 0x8cffe000u;
    r8 = 0;
    r9 = 0;
    r4 = param_1;
    r5 = param_2;
    r6 = param_3;
    r15 -= 4; wrf32(r15, fr[14]);
    r15 -= 4; wr32(r15, r8);
    r15 -= 4; wr32(r15, r9);
    r15 -= 4; wr32(r15, r4);
    r15 -= 4; wr32(r15, r5);
    r15 -= 4; wr32(r15, r6);

    r4 = rd32(r4);
    r5 = rd32(r5);
    r6 = rd32(r6);
    t = ((0x10u & r4) == 0); /* tst r0,r4 with r0 = 0x10 */
    fr[3] = 0.0f;
    r15 -= 4; wrf32(r15, fr[15]);
    fr[15] = rdf32(0x8c0fd5fc);
    fr[6] = rdf32(0x8c0fd604);
    fr[9] = rdf32(0x8c0fd608);
    fr[2] = rdf32(r6); r6 += 4;
    fr[1] = rdf32(r6); r6 += 4;
    fr[0] = rdf32(r6); r6 += 4;
    fr[3] = 1.0f;
    fr[6] = -fr[6];
    fr[4] = rdf32(0x8c0fd5f0);
    sh4_ftrv(&fr[0]);
    fr[8] = rdf32(0x8c0fd5f4);
    fr[9] = -fr[9];
    fr[7] = 0.0f;
    r4 += 12;
    r5 += 8;
    fr[14] = 1.0f;
    r8 = 1;
    r9 = 1;
    fr[10] = 0.0f;
    at_d0 = t;

    for (;;) {
        if (at_d0) {
            /* 8c0620d0 */
            fr[14] = fr[14] / fr[0];
            fr[11] = 0.0f;
            wrf32(r5, fr[0]);
            fr[7] = 0.0f;
            t = (fr[0] > fr[15]);
            r5 -= 4; wrf32(r5, fr[1]);
            fr[11] = sh4_fipr(&fr[0], &fr[8]);
            r5 -= 4; wrf32(r5, fr[2]);
            fr[7] = sh4_fipr(&fr[0], &fr[4]);
            wr32(r4, r0);
            wrf32(r4 + r0, fr[0]);
            r9 &= r8;
            fr[2] = rdf32(r6); r6 += 4;
            fr[1] = rdf32(r6); r6 += 4;
            fr[0] = rdf32(r6); r6 += 4;
            r8 = 0;
            wr32(r4, 0xffffffffu); /* delay slot: mov.l r1,@r4 with r1 = -1 */
            if (t) {
                /* 8c0620fa */
                fr[11] = fr[11] * fr[14];
                wrf32(r4, fr[14]);
                fr[7] = fr[7] * fr[14];
                r8 = 1;
            }
            /* 8c062102 */
            r7 -= 1;
            t = (r7 == 0);
            sh4_ftrv(&fr[0]);
            fr[14] = 1.0f; /* delay slot: fldi1 fr14 */
            if (t) {
                break;
            }
            /* 8c06210a */
            r4 -= 4; wrf32(r4, fr[11]);
            r5 += 20;
            r4 -= 4; wrf32(r4, fr[7]);
            r4 += 24;
            at_d0 = 0;
        } else {
            /* 8c062116 */
            fr[14] = fr[14] / fr[0];
            fr[11] = 0.0f;
            wrf32(r5, fr[0]);
            fr[7] = 0.0f;
            t = (fr[0] > fr[15]);
            r5 -= 4; wrf32(r5, fr[1]);
            fr[11] = sh4_fipr(&fr[0], &fr[8]);
            r5 -= 4; wrf32(r5, fr[2]);
            fr[7] = sh4_fipr(&fr[0], &fr[4]);
            wrf32(r4 + r0, fr[0]);
            r9 &= r8;
            fr[2] = rdf32(r6); r6 += 4;
            fr[1] = rdf32(r6); r6 += 4;
            fr[0] = rdf32(r6); r6 += 4;
            r8 = 0;
            wr32(r4, 0xffffffffu); /* delay slot: mov.l r1,@r4 with r1 = -1 */
            if (t) {
                /* 8c06213e */
                fr[11] = fr[11] * fr[14];
                wrf32(r4, fr[14]);
                fr[7] = fr[7] * fr[14];
                r8 = 1;
            }
            /* 8c062146 */
            r7 -= 1;
            t = (r7 == 0);
            sh4_ftrv(&fr[0]);
            fr[14] = 1.0f; /* delay slot: fldi1 fr14 */
            if (t) {
                break;
            }
            /* 8c0620c4 */
            r4 -= 4; wrf32(r4, fr[11]);
            r5 += 20;
            r4 -= 4; wrf32(r4, fr[7]);
            r4 += 24;
            at_d0 = 1;
        }
    }

    /* 8c06214e: epilogue. The original also pops the saved registers; those are reads only,
       and the values they restore are already known here, so the pops are not repeated. */
    r4 -= 4; wrf32(r4, fr[11]);
    r4 -= 4; wrf32(r4, fr[7]);
    r9 &= r8;
    r6 -= 12;
    r5 += 12;
    r4 += 12;
    wr32(param_3, r6);
    wr32(param_2, r5);
    wr32(param_1, r4);
    return r9;
}
