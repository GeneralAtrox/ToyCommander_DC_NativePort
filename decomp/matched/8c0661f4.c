#include "tc_rt.h"

void fn_8c0661f4(s32 param_r4, u32 param_r5, s32 param_r6, u32 param_r7, f32 param_fr4, f32 param_fr5, f32 param_fr6)
{
    u32 r10 = (u32)param_r4;
    u32 saved_r5 = param_r5;
    u32 saved_r7 = param_r7;
    u32 r6 = (u32)param_r6;
    u32 r1;
    u32 r7v;
    u32 a;
    u32 cur;
    s32 cnt;
    TcArgs args;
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

    fr4 = param_fr4;
    fr5 = param_fr5;
    fr6 = param_fr6;

    /* fr4 = param_fr4 * [r4+12] * param_fr5 * [0x8c066364]; stored at a+4 and a */
    fr3 = rdf32(r10 + 12);
    a = rd32(0x8c0fd67c);
    fr4 = fr4 * fr3;
    fr3 = rdf32(0x8c066364);
    fr4 = fr4 * fr5;
    fr4 = fr4 * fr3;
    wrf32(a + 4, fr4);
    wrf32(a, fr4);

    a = rd32(0x8c0fd67c);
    fr2 = rdf32(0x8c0fd604);
    fr1 = rdf32(a);
    fr1 = fr1 * fr2;
    wrf32(a, fr1);

    a = rd32(0x8c0fd67c);
    fr2 = rdf32(0x8c0fd608);
    r1 = r10 + 4;
    fr1 = rdf32(a + 4);
    fr1 = fr1 * fr2;
    wrf32(a + 4, fr1);

    /* angle = (r6 + 0x2000) as FPUL; fsca gives sin in fr0, cos in fr1 */
    r6 = r6 + 0x2000;
    a = rd32(0x8c0fd67c);
    sh4_fsca(r6, &fr0, &fr1);
    wrf32(a + 28, fr0);
    wrf32(a + 24, fr1);

    a = rd32(0x8c0fd67c);
    fr3 = rdf32(a + 24);
    wrf32(a + 12, fr3);

    a = rd32(0x8c0fd67c);
    fr3 = rdf32(a + 28);
    fr3 = -fr3;
    wrf32(a + 8, fr3);

    a = rd32(0x8c0fd67c);
    fr7 = rdf32(a);
    fr8 = rdf32(a + 24);
    fr4 = rdf32(a + 4);
    fr5 = rdf32(a + 28);
    fr8 = fr8 * fr7;
    fr5 = fr5 * fr4;
    wrf32(a + 24, fr8);
    wrf32(a + 28, fr5);

    a = rd32(0x8c0fd67c);
    fr7 = rdf32(a);
    fr8 = rdf32(a + 8);
    fr4 = rdf32(a + 4);
    fr5 = rdf32(a + 12);
    fr8 = fr8 * fr7;
    fr5 = fr5 * fr4;
    wrf32(a + 8, fr8);
    wrf32(a + 12, fr5);

    a = rd32(0x8c0fd67c);
    fr8 = rdf32(r1);
    fr7 = rdf32(a + 24);
    fr5 = rdf32(r1 + 4);
    fr4 = rdf32(a + 28);
    fr8 = fr8 - fr7;
    fr5 = fr5 - fr4;
    wrf32(a, fr8);
    wrf32(a + 4, fr5);

    a = rd32(0x8c0fd67c);
    fr5 = rdf32(a + 24);
    fr7 = rdf32(a + 28);
    fr8 = rdf32(r1);
    fr4 = rdf32(r1 + 4);
    fr5 = fr5 + fr8;
    fr7 = fr7 + fr4;
    wrf32(a + 24, fr5);
    wrf32(a + 28, fr7);

    a = rd32(0x8c0fd67c);
    fr8 = rdf32(r1);
    r7v = rd32(0x8c0fd67c) + 16;
    fr7 = rdf32(a + 8);
    fr5 = rdf32(r1 + 4);
    fr4 = rdf32(a + 12);
    fr8 = fr8 - fr7;
    fr5 = fr5 - fr4;
    wrf32(r7v, fr8);
    wrf32(r7v + 4, fr5);

    a = rd32(0x8c0fd67c);
    fr8 = rdf32(r1);
    fr5 = rdf32(a + 8);
    fr4 = rdf32(r1 + 4);
    fr7 = rdf32(a + 12);
    fr5 = fr5 + fr8;
    fr7 = fr7 + fr4;
    wrf32(a + 8, fr5);
    wrf32(a + 12, fr7);

    fr9 = rdf32(0x8c110dfc);
    fr5 = rdf32(0x8c110e04);
    fr8 = rdf32(0x8c110e08);
    a = rd32(0x8c0fd67c);
    fr7 = rdf32(0x8c110e00);

    /* scan up to 4 records of 12 bytes; stop at the first record whose values fall in range */
    cur = a;
    cnt = 4;
    for (;;) {
        fr4 = rdf32(cur);
        cur += 4;
        if (!(fr9 > fr4) && !(fr4 > fr5)) {
            fr4 = rdf32(cur);
            if (!(fr7 > fr4) && !(fr4 > fr8)) {
                break;
            }
        }
        cnt -= 1;
        cur += 8;
        if (cnt <= 0) {
            return;
        }
    }

    wrf32(0x8c0fc3b0, fr6);
    a = rd32(0x8c0fd67c);
    fr4 = rdf32(r10 + 12);

    args.r[0] = a;
    args.r[1] = saved_r7;
    args.r[2] = saved_r5;
    args.r[3] = r7v;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    args.fr[3] = fr7;
    args.fr[4] = fr8;
    args.fr[5] = fr9;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    (void)tc_call(0x8c075898, &args);
}
