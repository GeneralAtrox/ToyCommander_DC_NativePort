#include "tc_rt.h"

void fn_8c04f2ac(void)
{
    u32 r0 = 0, r3 = 0, r4 = 0, r15 = 0, pr = 0, fpul = 0;
    f32 fr0 = 0.0f, fr2 = 0.0f, fr3 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r3; (void)r4; (void)r15; (void)pr; (void)fpul; (void)fr0; (void)fr2; (void)fr3;
    /* 8c04f2ac  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c04f2ae  add #-12,r15 */
    r15 -= 12u;
    /* 8c04f2b0  mov.l @(0x8c04f33c),r3 */
    /* 8c04f2b2  jsr @r3; 8c04f2b4  nop */
    a.r[0] = 0;
    r0 = tc_call(0x8c0b427cu, &a);
    /* 8c04f2b6  mov.l @(0x8c04f340),r2 */
    /* 8c04f2b8  jsr @r2; 8c04f2ba  mov r15,r4 */
    r4 = r15;
    a.r[0] = r15;
    r0 = tc_call(0x8c0b42a6u, &a);
    /* 8c04f2bc  mov.b @(4,r15),r0 */
    /* 8c04f2be  mov r0,r3 */
    /* 8c04f2c0  extu.b r3,r3 */
    r3 = (u32)(s32)(s8)rd8(r15 + 4u) & 0xffu;
    /* 8c04f2c2  mov.b @(5,r15),r0 */
    r0 = (u32)(s32)(s8)rd8(r15 + 5u);
    /* 8c04f2c4  lds r3,fpul */
    fpul = r3;
    /* 8c04f2c6  mov r0,r3 */
    /* 8c04f2c8  extu.b r3,r3 */
    r3 = r0 & 0xffu;
    /* 8c04f2ca  mova @(0x8c04f344),r0 */
    /* 8c04f2cc  float fpul,fr3 */
    fr3 = (f32)(s32)fpul;
    /* 8c04f2ce  lds r3,fpul */
    /* 8c04f2d0  fmov.s @r0,fr0 */
    /* 8c04f2d2  mova @(0x8c04f348),r0 */
    /* 8c04f2d4  mov.l @(0x8c04f34c),r3 */
    /* 8c04f2d6  float fpul,fr2 */
    /* 8c04f2d8  fmul fr0,fr2 */
    fr2 = ((f32)(s32)r3) * rdf32(0x8c04f344u);
    /* 8c04f2da  fmov.s @r0,fr0 */
    fr0 = rdf32(0x8c04f348u);
    /* 8c04f2dc  mov.b @(6,r15),r0 */
    /* 8c04f2de  extu.b r0,r0 */
    r0 = (u32)(s32)(s8)rd8(r15 + 6u) & 0xffu;
    /* 8c04f2e0  fmac fr0,fr3,fr2 */
    fr2 = sh4_fmac(fr0, fr3, fr2);
    /* 8c04f2e2  ftrc fr2,fpul */
    fpul = (u32)sh4_ftrc(fr2);
    /* 8c04f2e4  sts fpul,r4 */
    r4 = fpul;
    /* 8c04f2e6  jsr @r3; 8c04f2e8  add r0,r4 */
    r4 += r0;
    a.r[0] = r4;
    r0 = tc_call(0x8c0682d8u, &a);
    /* 8c04f2ea  add #12,r15 */
    r15 += 12u;
    /* 8c04f2ec  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c04f2ee  rts; 8c04f2f0  nop */
    return;
}
