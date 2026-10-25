#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

u32 fn_8c0637d2(u32 param_1, u32 param_2, u32 param_3)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, pr = 0;
    f32 fr0 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f, fr12 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_1;
    r5 = (u32)param_2;
    r6 = (u32)param_3;
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    fr12 = sh4_fr(12);
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r4; (void)r5; (void)r6; (void)r7; (void)r11; (void)r12; (void)r13; (void)r15; (void)pr; (void)fr0; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10; (void)fr12;
    /* 8c0637d2  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c0637d4  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c0637d6  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c0637d8  fmov.s fr12,@-r15 */
    r15 -= 4u;
    wrf32(r15, fr12);
    /* 8c0637da  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c0637dc  add #-12,r15 */
    r15 -= 12u;
    /* 8c0637de  mov r5,r12 */
    r12 = r5;
    /* 8c0637e0  mov r6,r5 */
    /* 8c0637e2  mov r4,r11 */
    r11 = r4;
    /* 8c0637e4  mov r12,r4 */
    /* 8c0637e6  fmov.s @r5+,fr7 */
    fr7 = rdf32(r6);
    r5 = r6 + 4u;
    /* 8c0637e8  mov r15,r7 */
    r7 = r15;
    /* 8c0637ea  fmov.s @r4+,fr10 */
    fr10 = rdf32(r12);
    r4 = r12 + 4u;
    /* 8c0637ec  mov r6,r13 */
    r13 = r6;
    /* 8c0637ee  fmov.s @r5+,fr6 */
    fr6 = rdf32(r5);
    r5 += 4u;
    /* 8c0637f0  mov r7,r6 */
    /* 8c0637f2  fmov.s @r4+,fr9 */
    fr9 = rdf32(r4);
    r4 += 4u;
    /* 8c0637f4  add #8,r6 */
    r6 = r7 + 8u;
    /* 8c0637f6  fmov.s @r5,fr4 */
    fr4 = rdf32(r5);
    /* 8c0637f8  mov #12,r0 */
    /* 8c0637fa  fmov fr9,fr3 */
    fr3 = fr9;
    /* 8c0637fc  fmul fr7,fr9 */
    fr9 = fr9 * fr7;
    /* 8c0637fe  fmul fr4,fr3 */
    fr3 = fr3 * fr4;
    /* 8c063800  fmov.s @r4,fr5 */
    fr5 = rdf32(r4);
    /* 8c063802  fmov fr5,fr2 */
    fr2 = fr5;
    /* 8c063804  fmul fr7,fr5 */
    fr5 = fr5 * fr7;
    /* 8c063806  fmul fr6,fr2 */
    fr2 = fr2 * fr6;
    /* 8c063808  fmov fr3,fr8 */
    fr8 = fr3;
    /* 8c06380a  fmov fr10,fr3 */
    fr3 = fr10;
    /* 8c06380c  fmul fr6,fr10 */
    fr10 = fr10 * fr6;
    /* 8c06380e  fmul fr4,fr3 */
    fr3 = fr3 * fr4;
    /* 8c063810  fsub fr2,fr8 */
    fr8 = fr8 - fr2;
    /* 8c063812  fmov fr10,fr4 */
    /* 8c063814  fsub fr9,fr4 */
    fr4 = fr10 - fr9;
    /* 8c063816  fsub fr3,fr5 */
    fr5 = fr5 - fr3;
    /* 8c063818  fmov.s fr4,@r6 */
    wrf32(r6, fr4);
    /* 8c06381a  fmov.s fr5,@-r6 */
    r6 -= 4u;
    wrf32(r6, fr5);
    /* 8c06381c  fmov.s fr8,@r7 */
    wrf32(r7, fr8);
    /* 8c06381e  mov r15,r6 */
    r6 = r15;
    /* 8c063820  mov r6,r4 */
    /* 8c063822  mov r12,r5 */
    /* 8c063824  fmov.s @r5+,fr8 */
    fr8 = rdf32(r12);
    r5 = r12 + 4u;
    /* 8c063826  fmov.s @r4+,fr5 */
    fr5 = rdf32(r6);
    r4 = r6 + 4u;
    /* 8c063828  fmov.s @r5+,fr9 */
    fr9 = rdf32(r5);
    r5 += 4u;
    /* 8c06382a  fmov.s @r4+,fr6 */
    fr6 = rdf32(r4);
    r4 += 4u;
    /* 8c06382c  fmov.s @r5,fr4 */
    fr4 = rdf32(r5);
    /* 8c06382e  mov r13,r5 */
    /* 8c063830  fmov.s @(r0,r13),fr0 */
    fr0 = rdf32(r13 + 0xcu);
    /* 8c063832  fmov.s @r4,fr7 */
    fr7 = rdf32(r4);
    /* 8c063834  fmac fr0,fr8,fr5 */
    fr5 = sh4_fmac(fr0, fr8, fr5);
    /* 8c063836  fmac fr0,fr4,fr7 */
    fr7 = sh4_fmac(fr0, fr4, fr7);
    /* 8c063838  fmac fr0,fr9,fr6 */
    fr6 = sh4_fmac(fr0, fr9, fr6);
    /* 8c06383a  fmov.s fr7,@r4 */
    wrf32(r4, fr7);
    /* 8c06383c  fmov.s fr6,@-r4 */
    r4 -= 4u;
    wrf32(r4, fr6);
    /* 8c06383e  fmov.s fr5,@r6 */
    wrf32(r6, fr5);
    /* 8c063840  mov r15,r6 */
    r6 = r15;
    /* 8c063842  mov r6,r4 */
    /* 8c063844  fmov.s @r4+,fr6 */
    fr6 = rdf32(r6);
    r4 = r6 + 4u;
    /* 8c063846  fmov.s @r5+,fr8 */
    fr8 = rdf32(r13);
    r5 = r13 + 4u;
    /* 8c063848  fmov.s @r4+,fr7 */
    fr7 = rdf32(r4);
    r4 += 4u;
    /* 8c06384a  fmov.s @r5+,fr9 */
    fr9 = rdf32(r5);
    r5 += 4u;
    /* 8c06384c  fmov.s @(r0,r12),fr10 */
    fr10 = rdf32(r12 + 0xcu);
    /* 8c06384e  fmov.s @r5,fr4 */
    fr4 = rdf32(r5);
    /* 8c063850  fmov.s @r4,fr5 */
    fr5 = rdf32(r4);
    /* 8c063852  fmov fr10,fr0 */
    fr0 = fr10;
    /* 8c063854  fmac fr0,fr9,fr7 */
    fr7 = sh4_fmac(fr0, fr9, fr7);
    /* 8c063856  fmac fr0,fr4,fr5 */
    fr5 = sh4_fmac(fr0, fr4, fr5);
    /* 8c063858  fmac fr0,fr8,fr6 */
    fr6 = sh4_fmac(fr0, fr8, fr6);
    /* 8c06385a  fmov.s fr5,@r4 */
    wrf32(r4, fr5);
    /* 8c06385c  fmov.s fr7,@-r4 */
    r4 -= 4u;
    wrf32(r4, fr7);
    /* 8c06385e  mov.l @(0x8c0639f8),r3 */
    /* 8c063860  mov r13,r5 */
    /* 8c063862  fmov.s fr6,@r6 */
    wrf32(r6, fr6);
    /* 8c063864  fmov.s @(r0,r12),fr2 */
    /* 8c063866  fmov.s @(r0,r13),fr3 */
    /* 8c063868  fmul fr3,fr2 */
    /* 8c06386a  fmov fr2,fr12 */
    fr12 = (rdf32(r12 + 0xcu) * rdf32(r13 + 0xcu));
    /* 8c06386c  jsr @r3; 8c06386e  mov r12,r4 */
    r4 = r12;
    sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13); sh4_set_fr(12, fr12);
    a.r[0] = r12;
    a.r[1] = r13;
    r0 = tc_call(0x8c0612ccu, &a);
    fr0 = u2f(r0);
    r11 = sh4_r(11); fr12 = sh4_fr(12);
    /* 8c063870  mov r15,r3 */
    /* 8c063872  fsub fr0,fr12 */
    fr12 = fr12 - fr0;
    /* 8c063874  mov #12,r0 */
    r0 = 0xcu;
    /* 8c063876  fmov.s fr12,@(r0,r11) */
    wrf32(r0 + r11, fr12);
    /* 8c063878  mov.l @r3,r2 */
    r2 = rd32(r15);
    /* 8c06387a  mov.l @(4,r3),r1 */
    r1 = rd32(r15 + 4u);
    /* 8c06387c  mov.l r2,@r11 */
    wr32(r11, r2);
    /* 8c06387e  mov.l r1,@(4,r11) */
    wr32(r11 + 4u, r1);
    /* 8c063880  mov.l @(8,r3),r2 */
    /* 8c063882  mov.l r2,@(8,r11) */
    wr32(r11 + 8u, rd32(r15 + 8u));
    /* 8c063884  mov r11,r0 */
    r0 = r11;
    /* 8c063886  nop */
    /* 8c063888  add #12,r15 */
    r15 += 12u;
    /* 8c06388a  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c06388c  fmov.s @r15+,fr12 */
    fr12 = rdf32(r15);
    r15 += 4u;
    /* 8c06388e  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c063890  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c063892  rts; 8c063894  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13); sh4_set_fr(12, fr12);
    return r0;
}
