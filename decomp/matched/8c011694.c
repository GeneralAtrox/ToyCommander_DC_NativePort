#include "tc_rt.h"

void fn_8c011694(u32 param_2, u32 param_3, u32 param_4, u32 param_5)
{
    u32 r0 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r13 = 0, r15 = 0, pr = 0, fpul = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_2;
    r5 = (u32)param_3;
    r6 = (u32)param_4;
    r7 = (u32)param_5;
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r13; (void)r15; (void)pr; (void)fpul; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10;
    /* 8c011694  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c011696  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c011698  add #-16,r15 */
    r15 -= 16u;
    /* 8c01169a  lds r6,fpul */
    fpul = r6;
    /* 8c01169c  mov #4,r0 */
    /* 8c01169e  mov r4,r13 */
    r13 = r4;
    /* 8c0116a0  mov r5,r4 */
    /* 8c0116a2  mov r15,r2 */
    /* 8c0116a4  mov r15,r3 */
    r3 = r15;
    /* 8c0116a6  fsca fpul,dr0 */
    sh4_fsca(fpul, &fr0, &fr1);
    /* 8c0116a8  lds r7,fpul */
    fpul = r7;
    /* 8c0116aa  add #12,r2 */
    r2 = r15 + 12u;
    /* 8c0116ac  mov r13,r7 */
    /* 8c0116ae  add #24,r7 */
    r7 = r13 + 24u;
    /* 8c0116b0  mov r7,r6 */
    /* 8c0116b2  add #8,r6 */
    r6 = r7 + 8u;
    /* 8c0116b4  fmov.s fr0,@r2 */
    wrf32(r2, fr0);
    /* 8c0116b6  mov r15,r2 */
    /* 8c0116b8  fmov.s fr1,@r3 */
    wrf32(r3, fr1);
    /* 8c0116ba  fsca fpul,dr0 */
    sh4_fsca(fpul, &fr0, &fr1);
    /* 8c0116bc  mov r15,r3 */
    /* 8c0116be  add #8,r3 */
    r3 = r15 + 8u;
    /* 8c0116c0  add #4,r2 */
    r2 = r15 + 4u;
    /* 8c0116c2  fmov.s fr0,@r2 */
    wrf32(r2, fr0);
    /* 8c0116c4  fmov.s fr1,@r3 */
    wrf32(r3, fr1);
    /* 8c0116c6  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x4u);
    /* 8c0116c8  fmov.s @r15,fr2 */
    fr2 = rdf32(r15);
    /* 8c0116ca  fmov.s @r4+,fr5 */
    fr5 = rdf32(r5);
    r4 = r5 + 4u;
    /* 8c0116cc  fmul fr3,fr2 */
    fr2 = fr2 * fr3;
    /* 8c0116ce  fmov.s @r4+,fr6 */
    fr6 = rdf32(r4);
    r4 += 4u;
    /* 8c0116d0  fmov.s @r4,fr4 */
    fr4 = rdf32(r4);
    /* 8c0116d2  fmov fr2,fr7 */
    /* 8c0116d4  fneg fr7 */
    fr7 = -fr2;
    /* 8c0116d6  fmul fr7,fr6 */
    fr6 = fr6 * fr7;
    /* 8c0116d8  fmul fr7,fr5 */
    fr5 = fr5 * fr7;
    /* 8c0116da  fmul fr7,fr4 */
    fr4 = fr4 * fr7;
    /* 8c0116dc  mov #8,r0 */
    /* 8c0116de  fmov.s fr4,@r6 */
    wrf32(r6, fr4);
    /* 8c0116e0  fmov.s fr6,@-r6 */
    r6 -= 4u;
    wrf32(r6, fr6);
    /* 8c0116e2  mov r5,r6 */
    /* 8c0116e4  fmov.s fr5,@r7 */
    wrf32(r7, fr5);
    /* 8c0116e6  mov r13,r7 */
    /* 8c0116e8  add #24,r7 */
    r7 = r13 + 24u;
    /* 8c0116ea  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x8u);
    /* 8c0116ec  mov r7,r4 */
    /* 8c0116ee  fmov.s @r15,fr10 */
    fr10 = rdf32(r15);
    /* 8c0116f0  add #12,r6 */
    r6 = r5 + 12u;
    /* 8c0116f2  fmov.s @r4+,fr5 */
    fr5 = rdf32(r7);
    r4 = r7 + 4u;
    /* 8c0116f4  fmov.s @r6+,fr8 */
    fr8 = rdf32(r6);
    r6 += 4u;
    /* 8c0116f6  fmul fr3,fr10 */
    fr10 = fr10 * fr3;
    /* 8c0116f8  fmov.s @r4+,fr7 */
    fr7 = rdf32(r4);
    r4 += 4u;
    /* 8c0116fa  mov #12,r0 */
    /* 8c0116fc  fmov.s @r6+,fr9 */
    fr9 = rdf32(r6);
    r6 += 4u;
    /* 8c0116fe  fmov.s @r4,fr6 */
    fr6 = rdf32(r4);
    /* 8c011700  fmov.s @r6,fr4 */
    fr4 = rdf32(r6);
    /* 8c011702  mov r5,r6 */
    /* 8c011704  fmov fr10,fr0 */
    fr0 = fr10;
    /* 8c011706  fmac fr0,fr8,fr5 */
    fr5 = sh4_fmac(fr0, fr8, fr5);
    /* 8c011708  fmac fr0,fr4,fr6 */
    fr6 = sh4_fmac(fr0, fr4, fr6);
    /* 8c01170a  add #24,r6 */
    r6 = r5 + 24u;
    /* 8c01170c  fmac fr0,fr9,fr7 */
    fr7 = sh4_fmac(fr0, fr9, fr7);
    /* 8c01170e  fmov.s fr6,@r4 */
    wrf32(r4, fr6);
    /* 8c011710  fmov.s fr7,@-r4 */
    r4 -= 4u;
    wrf32(r4, fr7);
    /* 8c011712  fmov.s fr5,@r7 */
    wrf32(r7, fr5);
    /* 8c011714  mov r13,r7 */
    /* 8c011716  fmov.s @(r0,r15),fr10 */
    /* 8c011718  fneg fr10 */
    fr10 = -rdf32(r15 + 0xcu);
    /* 8c01171a  add #24,r7 */
    r7 = r13 + 24u;
    /* 8c01171c  fmov.s @r6+,fr8 */
    fr8 = rdf32(r6);
    r6 += 4u;
    /* 8c01171e  mov r7,r4 */
    /* 8c011720  fmov.s @r4+,fr6 */
    fr6 = rdf32(r7);
    r4 = r7 + 4u;
    /* 8c011722  fmov.s @r6+,fr9 */
    fr9 = rdf32(r6);
    r6 += 4u;
    /* 8c011724  fmov.s @r4+,fr5 */
    fr5 = rdf32(r4);
    r4 += 4u;
    /* 8c011726  fmov.s @r6,fr4 */
    fr4 = rdf32(r6);
    /* 8c011728  mov r13,r6 */
    /* 8c01172a  fmov.s @r4,fr7 */
    fr7 = rdf32(r4);
    /* 8c01172c  add #24,r6 */
    r6 = r13 + 24u;
    /* 8c01172e  fmov fr10,fr0 */
    fr0 = fr10;
    /* 8c011730  fmac fr0,fr9,fr5 */
    fr5 = sh4_fmac(fr0, fr9, fr5);
    /* 8c011732  fmac fr0,fr4,fr7 */
    fr7 = sh4_fmac(fr0, fr4, fr7);
    /* 8c011734  fmac fr0,fr8,fr6 */
    fr6 = sh4_fmac(fr0, fr8, fr6);
    /* 8c011736  fmov.s fr7,@r4 */
    wrf32(r4, fr7);
    /* 8c011738  fmov.s fr5,@-r4 */
    r4 -= 4u;
    wrf32(r4, fr5);
    /* 8c01173a  mov r13,r4 */
    /* 8c01173c  add #12,r4 */
    r4 = r13 + 12u;
    /* 8c01173e  fmov.s fr6,@r7 */
    wrf32(r7, fr6);
    /* 8c011740  mov.l @(24,r5),r2 */
    r2 = rd32(r5 + 24u);
    /* 8c011742  mov r13,r7 */
    r7 = r13;
    /* 8c011744  mov.l @(28,r5),r3 */
    r3 = rd32(r5 + 28u);
    /* 8c011746  mov.l r2,@(12,r13) */
    wr32(r13 + 12u, r2);
    /* 8c011748  mov.l r3,@(16,r13) */
    wr32(r13 + 16u, r3);
    /* 8c01174a  mov.l @(32,r5),r2 */
    r2 = rd32(r5 + 32u);
    /* 8c01174c  mov r13,r5 */
    /* 8c01174e  add #8,r5 */
    r5 = r13 + 8u;
    /* 8c011750  mov.l r2,@(20,r13) */
    wr32(r13 + 20u, r2);
    /* 8c011752  fmov.s @r4+,fr10 */
    fr10 = rdf32(r4);
    r4 += 4u;
    /* 8c011754  fmov.s @r6+,fr7 */
    fr7 = rdf32(r6);
    r6 += 4u;
    /* 8c011756  fmov.s @r4+,fr9 */
    fr9 = rdf32(r4);
    r4 += 4u;
    /* 8c011758  fmov.s @r4,fr5 */
    fr5 = rdf32(r4);
    /* 8c01175a  fmov.s @r6+,fr6 */
    fr6 = rdf32(r6);
    r6 += 4u;
    /* 8c01175c  fmov fr9,fr3 */
    fr3 = fr9;
    /* 8c01175e  fmul fr7,fr9 */
    fr9 = fr9 * fr7;
    /* 8c011760  fmov.s @r6,fr4 */
    fr4 = rdf32(r6);
    /* 8c011762  fmov fr5,fr2 */
    fr2 = fr5;
    /* 8c011764  fmul fr7,fr5 */
    fr5 = fr5 * fr7;
    /* 8c011766  fmul fr4,fr3 */
    fr3 = fr3 * fr4;
    /* 8c011768  mov.l @(0x8c0117ec),r2 */
    /* 8c01176a  fmul fr6,fr2 */
    fr2 = fr2 * fr6;
    /* 8c01176c  fmov fr3,fr8 */
    fr8 = fr3;
    /* 8c01176e  fmov fr10,fr3 */
    fr3 = fr10;
    /* 8c011770  fmul fr6,fr10 */
    fr10 = fr10 * fr6;
    /* 8c011772  fmul fr4,fr3 */
    fr3 = fr3 * fr4;
    /* 8c011774  fsub fr2,fr8 */
    fr8 = fr8 - fr2;
    /* 8c011776  fmov fr10,fr4 */
    /* 8c011778  fsub fr9,fr4 */
    fr4 = fr10 - fr9;
    /* 8c01177a  fsub fr3,fr5 */
    fr5 = fr5 - fr3;
    /* 8c01177c  fmov.s fr4,@r5 */
    wrf32(r5, fr4);
    /* 8c01177e  fmov.s fr5,@-r5 */
    r5 -= 4u;
    wrf32(r5, fr5);
    /* 8c011780  mov r7,r5 */
    /* 8c011782  fmov.s fr8,@r7 */
    wrf32(r7, fr8);
    /* 8c011784  jsr @r2; 8c011786  mov r7,r4 */
    r4 = r7;
    sh4_set_r(13, r13);
    a.r[0] = r7;
    a.r[1] = r7;
    r0 = tc_call(0x8c0612f4u, &a);
    r13 = sh4_r(13);
    /* 8c011788  mov r13,r4 */
    /* 8c01178a  mov r13,r6 */
    /* 8c01178c  fmov.s @r6+,fr6 */
    fr6 = rdf32(r13);
    r6 = r13 + 4u;
    /* 8c01178e  add #24,r4 */
    r4 = r13 + 24u;
    /* 8c011790  fmov.s @r4+,fr10 */
    fr10 = rdf32(r4);
    r4 += 4u;
    /* 8c011792  mov r13,r7 */
    /* 8c011794  fmov.s @r6+,fr7 */
    fr7 = rdf32(r6);
    r6 += 4u;
    /* 8c011796  add #12,r7 */
    r7 = r13 + 12u;
    /* 8c011798  fmov.s @r4+,fr9 */
    fr9 = rdf32(r4);
    r4 += 4u;
    /* 8c01179a  mov r7,r5 */
    /* 8c01179c  fmov.s @r6,fr4 */
    fr4 = rdf32(r6);
    /* 8c01179e  add #8,r5 */
    r5 = r7 + 8u;
    /* 8c0117a0  fmov fr9,fr3 */
    fr3 = fr9;
    /* 8c0117a2  fmul fr6,fr9 */
    fr9 = fr9 * fr6;
    /* 8c0117a4  fmul fr4,fr3 */
    fr3 = fr3 * fr4;
    /* 8c0117a6  fmov.s @r4,fr5 */
    fr5 = rdf32(r4);
    /* 8c0117a8  fmov fr5,fr2 */
    fr2 = fr5;
    /* 8c0117aa  fmul fr6,fr5 */
    fr5 = fr5 * fr6;
    /* 8c0117ac  fmul fr7,fr2 */
    fr2 = fr2 * fr7;
    /* 8c0117ae  fmov fr3,fr8 */
    fr8 = fr3;
    /* 8c0117b0  fmov fr10,fr3 */
    fr3 = fr10;
    /* 8c0117b2  fmul fr7,fr10 */
    fr10 = fr10 * fr7;
    /* 8c0117b4  fmul fr4,fr3 */
    fr3 = fr3 * fr4;
    /* 8c0117b6  fsub fr2,fr8 */
    fr8 = fr8 - fr2;
    /* 8c0117b8  fmov fr10,fr4 */
    /* 8c0117ba  fsub fr9,fr4 */
    fr4 = fr10 - fr9;
    /* 8c0117bc  fsub fr3,fr5 */
    fr5 = fr5 - fr3;
    /* 8c0117be  fmov.s fr4,@r5 */
    wrf32(r5, fr4);
    /* 8c0117c0  fmov.s fr5,@-r5 */
    r5 -= 4u;
    wrf32(r5, fr5);
    /* 8c0117c2  mov r13,r5 */
    /* 8c0117c4  add #12,r5 */
    r5 = r13 + 12u;
    /* 8c0117c6  fmov.s fr8,@r7 */
    wrf32(r7, fr8);
    /* 8c0117c8  mov.l @(0x8c0117ec),r2 */
    /* 8c0117ca  mov r13,r4 */
    r4 = r13;
    /* 8c0117cc  jsr @r2; 8c0117ce  add #12,r4 */
    r4 += 12u;
    a.r[0] = r4;
    a.r[1] = r5;
    r0 = tc_call(0x8c0612f4u, &a);
    r13 = sh4_r(13);
    /* 8c0117d0  mov.l @(0x8c0117f0),r3 */
    /* 8c0117d2  mov r13,r5 */
    /* 8c0117d4  jsr @r3; 8c0117d6  mov r13,r4 */
    r4 = r13;
    a.r[0] = r13;
    a.r[1] = r13;
    r0 = tc_call(0x8c062e1eu, &a);
    /* 8c0117d8  add #16,r15 */
    r15 += 16u;
    /* 8c0117da  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c0117dc  rts; 8c0117de  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(13, r13);
    return;
}
