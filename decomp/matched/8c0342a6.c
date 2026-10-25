#include "tc_rt.h"

void fn_8c0342a6(u32 param_r4, u32 param_r5, f32 param_fr4, f32 param_fr5, f32 param_fr6)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r13 = 0, r15 = 0, pr = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r5 = (u32)param_r5;
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    fr5 = param_fr5;
    fr6 = param_fr6;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r13; (void)r15; (void)pr; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10;
    /* 8c0342a6  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c0342a8  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c0342aa  add #-16,r15 */
    r15 -= 16u;
    /* 8c0342ac  mov #8,r0 */
    r0 = 0x8u;
    /* 8c0342ae  mov.l r5,@(12,r15) */
    wr32(r15 + 12u, r5);
    /* 8c0342b0  fmov.s fr4,@(r0,r15) */
    wrf32(r0 + r15, fr4);
    /* 8c0342b2  mov #0,r5 */
    /* 8c0342b4  mov #4,r0 */
    r0 = 0x4u;
    /* 8c0342b6  fmov.s fr5,@(r0,r15) */
    wrf32(r0 + r15, fr5);
    /* 8c0342b8  fmov.s fr6,@r15 */
    wrf32(r15, fr6);
    /* 8c0342ba  mov.b r5,@r4 */
    wr8(r4, (u8)0x0u);
    /* 8c0342bc  mov r5,r0 */
    /* 8c0342be  nop */
    /* 8c0342c0  mov.b r0,@(1,r4) */
    wr8(r4 + 1u, (u8)0x0u);
    /* 8c0342c2  mov r4,r13 */
    /* 8c0342c4  mov.w r0,@(2,r4) */
    wr16(r4 + 2u, (u16)0x0u);
    /* 8c0342c6  mova @(0x8c0343fc),r0 */
    /* 8c0342c8  fmov.s @r0,fr4 */
    fr4 = rdf32(0x8c0343fcu);
    /* 8c0342ca  mov #8,r0 */
    /* 8c0342cc  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x8u);
    /* 8c0342ce  mov #8,r0 */
    r0 = 0x8u;
    /* 8c0342d0  add #4,r13 */
    r13 = r4 + 4u;
    /* 8c0342d2  fmul fr4,fr3 */
    fr3 = fr3 * fr4;
    /* 8c0342d4  mov r13,r5 */
    /* 8c0342d6  add #64,r5 */
    r5 = r13 + 64u;
    /* 8c0342d8  mov r5,r4 */
    /* 8c0342da  add #8,r4 */
    r4 = r5 + 8u;
    /* 8c0342dc  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c0342de  mov #4,r0 */
    /* 8c0342e0  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x4u);
    /* 8c0342e2  mov #4,r0 */
    r0 = 0x4u;
    /* 8c0342e4  fmul fr4,fr2 */
    fr2 = fr2 * fr4;
    /* 8c0342e6  fmov.s fr2,@(r0,r15) */
    wrf32(r0 + r15, fr2);
    /* 8c0342e8  mov #8,r0 */
    /* 8c0342ea  fmov.s @r15,fr1 */
    fr1 = rdf32(r15);
    /* 8c0342ec  fmov fr2,fr5 */
    fr5 = fr2;
    /* 8c0342ee  fmul fr4,fr1 */
    fr1 = fr1 * fr4;
    /* 8c0342f0  fmov fr1,fr6 */
    fr6 = fr1;
    /* 8c0342f2  fmov.s fr1,@r15 */
    wrf32(r15, fr1);
    /* 8c0342f4  fmov.s @(r0,r15),fr4 */
    fr4 = rdf32(r15 + 0x8u);
    /* 8c0342f6  fmov.s fr6,@r4 */
    wrf32(r4, fr6);
    /* 8c0342f8  fmov.s fr5,@-r4 */
    r4 -= 4u;
    wrf32(r4, fr5);
    /* 8c0342fa  mov r13,r4 */
    r4 = r13;
    /* 8c0342fc  fmov.s fr4,@r5 */
    wrf32(r5, fr4);
    /* 8c0342fe  fldi1 fr4 */
    fr4 = 1.0f;
    /* 8c034300  mov.l @(0x8c034400),r2 */
    /* 8c034302  jsr @r2; 8c034304  add #28,r4 */
    r4 += 28u;
    sh4_set_r(13, r13);
    a.r[0] = r4;
    a.fr[0] = fr4;
    r0 = tc_call(0x8c0622f6u, &a);
    r13 = sh4_r(13);
    /* 8c034306  mov r13,r6 */
    /* 8c034308  add #16,r6 */
    r6 = r13 + 16u;
    /* 8c03430a  mov r13,r5 */
    /* 8c03430c  add #28,r5 */
    r5 = r13 + 28u;
    /* 8c03430e  mov r6,r4 */
    /* 8c034310  mov #8,r0 */
    /* 8c034312  mov.l @(12,r15),r3 */
    r3 = rd32(r15 + 12u);
    /* 8c034314  mov.l @r3,r2 */
    r2 = rd32(r3);
    /* 8c034316  mov.l @(4,r3),r1 */
    r1 = rd32(r3 + 4u);
    /* 8c034318  mov.l r2,@(16,r13) */
    wr32(r13 + 16u, r2);
    /* 8c03431a  mov.l r1,@(20,r13) */
    wr32(r13 + 20u, r1);
    /* 8c03431c  mov.l @(8,r3),r2 */
    /* 8c03431e  mov.l r2,@(24,r13) */
    wr32(r13 + 24u, rd32(r3 + 8u));
    /* 8c034320  fmov.s @r5+,fr9 */
    fr9 = rdf32(r5);
    r5 += 4u;
    /* 8c034322  fmov.s @r4+,fr5 */
    fr5 = rdf32(r6);
    r4 = r6 + 4u;
    /* 8c034324  fmov.s @r5+,fr8 */
    fr8 = rdf32(r5);
    r5 += 4u;
    /* 8c034326  fmov.s @r4+,fr6 */
    fr6 = rdf32(r4);
    r4 += 4u;
    /* 8c034328  fmov.s @(r0,r15),fr10 */
    fr10 = rdf32(r15 + 0x8u);
    /* 8c03432a  mov #4,r0 */
    /* 8c03432c  fmov.s @r5,fr4 */
    fr4 = rdf32(r5);
    /* 8c03432e  mov r13,r5 */
    /* 8c034330  fmov.s @r4,fr7 */
    fr7 = rdf32(r4);
    /* 8c034332  add #40,r5 */
    r5 = r13 + 40u;
    /* 8c034334  fmov fr10,fr0 */
    fr0 = fr10;
    /* 8c034336  fmac fr0,fr9,fr5 */
    fr5 = sh4_fmac(fr0, fr9, fr5);
    /* 8c034338  fmac fr0,fr4,fr7 */
    fr7 = sh4_fmac(fr0, fr4, fr7);
    /* 8c03433a  fmac fr0,fr8,fr6 */
    fr6 = sh4_fmac(fr0, fr8, fr6);
    /* 8c03433c  fmov.s fr7,@r4 */
    wrf32(r4, fr7);
    /* 8c03433e  fmov.s fr6,@-r4 */
    r4 -= 4u;
    wrf32(r4, fr6);
    /* 8c034340  fmov.s fr5,@r6 */
    wrf32(r6, fr5);
    /* 8c034342  mov r13,r6 */
    /* 8c034344  fmov.s @(r0,r15),fr10 */
    fr10 = rdf32(r15 + 0x4u);
    /* 8c034346  add #16,r6 */
    r6 = r13 + 16u;
    /* 8c034348  fmov.s @r5+,fr9 */
    fr9 = rdf32(r5);
    r5 += 4u;
    /* 8c03434a  mov r6,r4 */
    /* 8c03434c  fmov.s @r4+,fr7 */
    fr7 = rdf32(r6);
    r4 = r6 + 4u;
    /* 8c03434e  fmov.s @r5+,fr8 */
    fr8 = rdf32(r5);
    r5 += 4u;
    /* 8c034350  fmov.s @r4+,fr6 */
    fr6 = rdf32(r4);
    r4 += 4u;
    /* 8c034352  fmov fr10,fr0 */
    fr0 = fr10;
    /* 8c034354  fmac fr0,fr9,fr7 */
    fr7 = sh4_fmac(fr0, fr9, fr7);
    /* 8c034356  fmov.s @r5,fr4 */
    fr4 = rdf32(r5);
    /* 8c034358  fmac fr0,fr8,fr6 */
    fr6 = sh4_fmac(fr0, fr8, fr6);
    /* 8c03435a  fmov.s @r4,fr5 */
    fr5 = rdf32(r4);
    /* 8c03435c  mov r13,r5 */
    /* 8c03435e  add #52,r5 */
    r5 = r13 + 52u;
    /* 8c034360  fmac fr0,fr4,fr5 */
    fr5 = sh4_fmac(fr0, fr4, fr5);
    /* 8c034362  fmov.s fr5,@r4 */
    wrf32(r4, fr5);
    /* 8c034364  fmov.s fr6,@-r4 */
    r4 -= 4u;
    wrf32(r4, fr6);
    /* 8c034366  fmov.s fr7,@r6 */
    wrf32(r6, fr7);
    /* 8c034368  mov r13,r6 */
    /* 8c03436a  add #16,r6 */
    r6 = r13 + 16u;
    /* 8c03436c  fmov.s @r5+,fr9 */
    fr9 = rdf32(r5);
    r5 += 4u;
    /* 8c03436e  mov r6,r4 */
    /* 8c034370  fmov.s @r4+,fr5 */
    fr5 = rdf32(r6);
    r4 = r6 + 4u;
    /* 8c034372  fmov.s @r5+,fr8 */
    fr8 = rdf32(r5);
    r5 += 4u;
    /* 8c034374  fmov.s @r4+,fr7 */
    fr7 = rdf32(r4);
    r4 += 4u;
    /* 8c034376  fmov.s @r15,fr10 */
    fr10 = rdf32(r15);
    /* 8c034378  fmov.s @r5,fr4 */
    fr4 = rdf32(r5);
    /* 8c03437a  fmov.s @r4,fr6 */
    fr6 = rdf32(r4);
    /* 8c03437c  fmov fr10,fr0 */
    fr0 = fr10;
    /* 8c03437e  fmac fr0,fr8,fr7 */
    fr7 = sh4_fmac(fr0, fr8, fr7);
    /* 8c034380  fmac fr0,fr4,fr6 */
    fr6 = sh4_fmac(fr0, fr4, fr6);
    /* 8c034382  fmac fr0,fr9,fr5 */
    fr5 = sh4_fmac(fr0, fr9, fr5);
    /* 8c034384  fmov.s fr6,@r4 */
    wrf32(r4, fr6);
    /* 8c034386  fmov.s fr7,@-r4 */
    r4 -= 4u;
    wrf32(r4, fr7);
    /* 8c034388  mov r13,r4 */
    r4 = r13;
    /* 8c03438a  fmov.s fr5,@r6 */
    wrf32(r6, fr5);
    /* 8c03438c  add #16,r15 */
    r15 += 16u;
    /* 8c03438e  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c034390  mov.l @(0x8c034404),r2 */
    /* 8c034392  jmp @r2; 8c034394  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(13, r13);
    a.r[0] = r4;
    a.fr[0] = 0;
    r0 = tc_call(0x8c05ff8cu, &a);
    return;
}
