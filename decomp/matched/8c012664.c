#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

void fn_8c012664(u32 param_1, u32 param_2, u32 param_3, s32 param_4)
{
    u32 r0 = 0, r4 = 0, r5 = 0, r8 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, pr = 0;
    f32 fr0 = 0.0f, fr3 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_1;
    r5 = (u32)param_2;
    r8 = sh4_r(8);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r4; (void)r5; (void)r8; (void)r11; (void)r12; (void)r13; (void)r15; (void)pr; (void)fr0; (void)fr3;
    /* 8c012664  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c012666  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c012668  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c01266a  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c01266c  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c01266e  add #-28,r15 */
    r15 -= 28u;
    /* 8c012670  mov.l @(0x8c012784),r11 */
    r11 = 0x8c0612ccu;
    /* 8c012672  mov r7,r13 */
    r13 = (u32)param_4;
    /* 8c012674  mov.l r4,@(8,r15) */
    wr32(r15 + 8u, r4);
    /* 8c012676  mov r6,r12 */
    r12 = param_3;
    /* 8c012678  mov.l r5,@(12,r15) */
    wr32(r15 + 12u, r5);
    /* 8c01267a  mov r7,r5 */
    /* 8c01267c  jsr @r11; 8c01267e  mov r6,r4 */
    r4 = param_3;
    sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    a.r[0] = param_3;
    a.r[1] = (u32)param_4;
    r0 = tc_call(0x8c0612ccu, &a);
    fr0 = u2f(r0);
    r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c012680  mov r13,r5 */
    /* 8c012682  mov #4,r0 */
    r0 = 0x4u;
    /* 8c012684  add #24,r5 */
    r5 = r13 + 24u;
    /* 8c012686  fmov.s fr0,@(r0,r15) */
    wrf32(r0 + r15, fr0);
    /* 8c012688  jsr @r11; 8c01268a  mov r12,r4 */
    r4 = r12;
    a.r[0] = r12;
    a.r[1] = r5;
    r0 = tc_call(r11, &a);
    fr0 = u2f(r0);
    r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c01268c  mov r13,r5 */
    /* 8c01268e  mov #16,r0 */
    r0 = 0x10u;
    /* 8c012690  add #12,r5 */
    r5 = r13 + 12u;
    /* 8c012692  fmov.s fr0,@(r0,r15) */
    wrf32(r0 + r15, fr0);
    /* 8c012694  jsr @r11; 8c012696  mov r12,r4 */
    r4 = r12;
    a.r[0] = r12;
    a.r[1] = r5;
    r0 = tc_call(r11, &a);
    fr0 = u2f(r0);
    /* 8c012698  fmov.s fr0,@r15 */
    wrf32(r15, fr0);
    /* 8c01269a  fmul fr0,fr0 */
    fr0 = fr0 * fr0;
    /* 8c01269c  mov #4,r0 */
    /* 8c01269e  mov.l @(0x8c012788),r3 */
    /* 8c0126a0  mov r15,r4 */
    r4 = r15;
    /* 8c0126a2  fmov fr0,fr3 */
    fr3 = fr0;
    /* 8c0126a4  fmov.s @(r0,r15),fr0 */
    fr0 = rdf32(r15 + 0x4u);
    /* 8c0126a6  mov #24,r0 */
    r0 = 0x18u;
    /* 8c0126a8  fmov fr0,fr2 */
    /* 8c0126aa  fmac fr0,fr2,fr3 */
    fr3 = sh4_fmac(fr0, fr0, fr3);
    /* 8c0126ac  fsqrt fr3 */
    fr3 = sh4_fsqrt_rm(fr3);
    /* 8c0126ae  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c0126b0  mov #16,r0 */
    /* 8c0126b2  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x10u);
    /* 8c0126b4  mov #20,r0 */
    r0 = 0x14u;
    /* 8c0126b6  fneg fr3 */
    fr3 = -fr3;
    /* 8c0126b8  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c0126ba  mov.l @(8,r15),r8 */
    r8 = rd32(r15 + 8u);
    /* 8c0126bc  jsr @r3; 8c0126be  add #20,r4 */
    r4 += 20u;
    sh4_set_r(8, r8);
    a.r[0] = r4;
    a.r[1] = 0;
    r0 = tc_call(0x8c0115e4u, &a);
    r8 = sh4_r(8);
    /* 8c0126c0  mov.l r0,@r8 */
    wr32(r8, r0);
    /* 8c0126c2  mov #24,r0 */
    r0 = 0x18u;
    /* 8c0126c4  fmov.s @r15,fr3 */
    fr3 = rdf32(r15);
    /* 8c0126c6  mov r15,r4 */
    r4 = r15;
    /* 8c0126c8  mov.l @(0x8c012788),r3 */
    /* 8c0126ca  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c0126cc  mov #4,r0 */
    /* 8c0126ce  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x4u);
    /* 8c0126d0  mov #20,r0 */
    r0 = 0x14u;
    /* 8c0126d2  fneg fr3 */
    fr3 = -fr3;
    /* 8c0126d4  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c0126d6  mov.l @(12,r15),r8 */
    r8 = rd32(r15 + 12u);
    /* 8c0126d8  jsr @r3; 8c0126da  add #20,r4 */
    r4 += 20u;
    sh4_set_r(8, r8);
    a.r[0] = r4;
    a.r[1] = 0;
    r0 = tc_call(0x8c0115e4u, &a);
    r8 = sh4_r(8);
    /* 8c0126dc  mov.l r0,@r8 */
    wr32(r8, r0);
    /* 8c0126de  add #28,r15 */
    r15 += 28u;
    /* 8c0126e0  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c0126e2  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c0126e4  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c0126e6  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c0126e8  rts; 8c0126ea  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
