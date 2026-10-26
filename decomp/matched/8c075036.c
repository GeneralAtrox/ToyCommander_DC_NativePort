#include "tc_rt.h"

void fn_8c075036(u32 param_r4, u32 param_r5, u32 param_r6)
{
    u32 r0 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0;
    f32 fr0 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f, fr11 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r5 = (u32)param_r5;
    r6 = (u32)param_r6;
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r3; (void)r4; (void)r5; (void)r6; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fr0; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10; (void)fr11;
    /* 8c075036  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c075038  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c07503a  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c07503c  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c07503e  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c075040  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c075042  add #-36,r15 */
    r15 -= 36u;
    /* 8c075044  mov.l @(0x8c0750b0),r9 */
    r9 = 0x8c0fc398u;
    /* 8c075046  mov #48,r0 */
    /* 8c075048  mov r4,r11 */
    r11 = r4;
    /* 8c07504a  mov r4,r12 */
    r12 = r4;
    /* 8c07504c  mov.l @r9,r3 */
    r3 = rd32(0x8c0fc398u);
    /* 8c07504e  mov r15,r13 */
    /* 8c075050  mov.l @r9,r10 */
    r10 = rd32(0x8c0fc398u);
    /* 8c075052  mov r15,r4 */
    r4 = r15;
    /* 8c075054  fmov.s @(r0,r3),fr3 */
    fr3 = rdf32(r3 + 0x30u);
    /* 8c075056  add #12,r13 */
    r13 = r15 + 12u;
    /* 8c075058  mov.l @(0x8c0750b4),r3 */
    /* 8c07505a  add #12,r11 */
    r11 += 12u;
    /* 8c07505c  mov.l @r10,r10 */
    r10 = rd32(r10);
    /* 8c07505e  fmov.s fr3,@r15 */
    wrf32(r15, fr3);
    /* 8c075060  jsr @r3; 8c075062  add #12,r4 */
    r4 += 12u;
    sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    r0 = tc_call(0x8c053fd8u, &a);
    r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c075064  mov.l @(0x8c0750b8),r5 */
    /* 8c075066  mov r13,r6 */
    /* 8c075068  fmov.s @r6+,fr6 */
    fr6 = rdf32(r13);
    r6 = r13 + 4u;
    /* 8c07506a  mov r11,r4 */
    /* 8c07506c  fmov.s @r5+,fr8 */
    fr8 = rdf32(0x8c0fc3c8u);
    r5 = 0x8c0fc3ccu;
    /* 8c07506e  add #8,r4 */
    r4 = r11 + 8u;
    /* 8c075070  fmov.s @r6+,fr7 */
    fr7 = rdf32(r6);
    r6 += 4u;
    /* 8c075072  mov #1,r2 */
    /* 8c075074  fmov.s @r5+,fr9 */
    fr9 = rdf32(r5);
    r5 += 4u;
    /* 8c075076  fadd fr6,fr8 */
    fr8 = fr8 + fr6;
    /* 8c075078  fmov.s @r6,fr4 */
    fr4 = rdf32(r6);
    /* 8c07507a  tst r10,r2 */
    t = (0x1u & r10) == 0;
    /* 8c07507c  fmov.s @r5,fr5 */
    fr5 = rdf32(r5);
    /* 8c07507e  fadd fr7,fr9 */
    fr9 = fr9 + fr7;
    /* 8c075080  fadd fr4,fr5 */
    fr5 = fr5 + fr4;
    /* 8c075082  fmov.s fr5,@r4 */
    wrf32(r4, fr5);
    /* 8c075084  fmov.s fr9,@-r4 */
    r4 -= 4u;
    wrf32(r4, fr9);
    /* 8c075086  bt/s 0x8c0750bc; 8c075088  fmov.s fr8,@r11 */
    wrf32(r11, fr8);
    if (!t) {
        /* 8c07508a  mov.l @r9,r6 */
        r6 = rd32(r9);
        /* 8c07508c  mov r12,r4 */
        /* 8c07508e  mov.l @(0x8c0750b8),r5 */
        /* 8c075090  add #8,r4 */
        r4 = r12 + 8u;
        /* 8c075092  add #4,r6 */
        r6 += 4u;
        /* 8c075094  fmov.s @r5+,fr9 */
        fr9 = rdf32(0x8c0fc3c8u);
        r5 = 0x8c0fc3ccu;
        /* 8c075096  fmov.s @r6+,fr7 */
        fr7 = rdf32(r6);
        r6 += 4u;
        /* 8c075098  fmov.s @r5+,fr8 */
        fr8 = rdf32(r5);
        r5 += 4u;
        /* 8c07509a  fmov.s @r6+,fr6 */
        fr6 = rdf32(r6);
        r6 += 4u;
        /* 8c07509c  fmul fr7,fr9 */
        fr9 = fr9 * fr7;
        /* 8c07509e  fmov.s @r5,fr5 */
        fr5 = rdf32(r5);
        /* 8c0750a0  fmov.s @r6,fr4 */
        fr4 = rdf32(r6);
        /* 8c0750a2  fmul fr6,fr8 */
        fr8 = fr8 * fr6;
        /* 8c0750a4  fmul fr4,fr5 */
        fr5 = fr5 * fr4;
        /* 8c0750a6  fmov.s fr5,@r4 */
        wrf32(r4, fr5);
        /* 8c0750a8  fmov.s fr8,@-r4 */
        r4 -= 4u;
        wrf32(r4, fr8);
        /* 8c0750aa  bra 0x8c0750c8; 8c0750ac  fmov.s fr9,@r12 */
        wrf32(r12, fr9);
    } else {
        /* 8c0750bc  mov r12,r4 */
        /* 8c0750be  add #8,r4 */
        r4 = r12 + 8u;
        /* 8c0750c0  fldi0 fr4 */
        fr4 = 0.0f;
        /* 8c0750c2  fmov.s fr4,@r12 */
        wrf32(r12, fr4);
        /* 8c0750c4  fmov.s fr4,@r4 */
        wrf32(r4, fr4);
        /* 8c0750c6  fmov.s fr4,@-r4 */
        r4 -= 4u;
        wrf32(r4, fr4);
    }
    /* 8c0750c8  mov #2,r2 */
    /* 8c0750ca  tst r10,r2 */
    /* 8c0750cc  bt 0x8c0750fe */
    if ((0x2u & r10) != 0) {
        /* 8c0750ce  mov.l @r9,r6 */
        r6 = rd32(r9);
        /* 8c0750d0  mov r13,r4 */
        /* 8c0750d2  mov r12,r5 */
        /* 8c0750d4  fmov.s @r4+,fr3 */
        fr3 = rdf32(r13);
        r4 = r13 + 4u;
        /* 8c0750d6  add #16,r6 */
        r6 += 16u;
        /* 8c0750d8  fmov.s @r5+,fr8 */
        fr8 = rdf32(r12);
        r5 = r12 + 4u;
        /* 8c0750da  mov #8,r0 */
        r0 = 0x8u;
        /* 8c0750dc  fmov.s @r5+,fr10 */
        fr10 = rdf32(r5);
        r5 += 4u;
        /* 8c0750de  fmov.s @r5,fr9 */
        fr9 = rdf32(r5);
        /* 8c0750e0  fmov.s fr3,@(r0,r15) */
        wrf32(r0 + r15, fr3);
        /* 8c0750e2  fmov.s @r6+,fr7 */
        fr7 = rdf32(r6);
        r6 += 4u;
        /* 8c0750e4  fmov.s @r4+,fr11 */
        fr11 = rdf32(r4);
        r4 += 4u;
        /* 8c0750e6  fmov fr7,fr0 */
        /* 8c0750e8  fmac fr0,fr3,fr8 */
        fr8 = sh4_fmac(fr7, fr3, fr8);
        /* 8c0750ea  fmov.s @r6+,fr5 */
        fr5 = rdf32(r6);
        r6 += 4u;
        /* 8c0750ec  fmov.s @r4,fr6 */
        fr6 = rdf32(r4);
        /* 8c0750ee  fmov.s @r6,fr4 */
        fr4 = rdf32(r6);
        /* 8c0750f0  fmov fr5,fr0 */
        /* 8c0750f2  fmac fr0,fr11,fr10 */
        fr10 = sh4_fmac(fr5, fr11, fr10);
        /* 8c0750f4  fmov fr4,fr0 */
        /* 8c0750f6  fmac fr0,fr6,fr9 */
        fr9 = sh4_fmac(fr4, fr6, fr9);
        /* 8c0750f8  fmov.s fr9,@r5 */
        wrf32(r5, fr9);
        /* 8c0750fa  fmov.s fr10,@-r5 */
        r5 -= 4u;
        wrf32(r5, fr10);
        /* 8c0750fc  fmov.s fr8,@r12 */
        wrf32(r12, fr8);
    }
    /* 8c0750fe  mov r12,r4 */
    /* 8c075100  fmov.s @r15,fr3 */
    fr3 = rdf32(r15);
    /* 8c075102  fmov.s @r4+,fr6 */
    fr6 = rdf32(r12);
    r4 = r12 + 4u;
    /* 8c075104  mov r12,r5 */
    /* 8c075106  fldi1 fr7 */
    /* 8c075108  fsub fr3,fr7 */
    fr7 = (1.0f) - fr3;
    /* 8c07510a  fmov.s @r4+,fr5 */
    fr5 = rdf32(r4);
    r4 += 4u;
    /* 8c07510c  add #8,r5 */
    r5 = r12 + 8u;
    /* 8c07510e  mov #4,r2 */
    /* 8c075110  fmov.s @r4,fr4 */
    fr4 = rdf32(r4);
    /* 8c075112  mov r11,r4 */
    /* 8c075114  fmul fr7,fr6 */
    fr6 = fr6 * fr7;
    /* 8c075116  tst r2,r10 */
    t = (r10 & 0x4u) == 0;
    /* 8c075118  fmul fr7,fr4 */
    fr4 = fr4 * fr7;
    /* 8c07511a  fmul fr7,fr5 */
    fr5 = fr5 * fr7;
    /* 8c07511c  fmov.s fr4,@r5 */
    wrf32(r5, fr4);
    /* 8c07511e  fmov.s fr5,@-r5 */
    r5 -= 4u;
    wrf32(r5, fr5);
    /* 8c075120  mov r11,r5 */
    /* 8c075122  fmov.s fr6,@r12 */
    wrf32(r12, fr6);
    /* 8c075124  add #8,r5 */
    r5 = r11 + 8u;
    /* 8c075126  fmov.s @r4+,fr6 */
    fr6 = rdf32(r11);
    r4 = r11 + 4u;
    /* 8c075128  fmov.s @r15,fr3 */
    fr3 = rdf32(r15);
    /* 8c07512a  fmov.s @r4+,fr5 */
    fr5 = rdf32(r4);
    r4 += 4u;
    /* 8c07512c  fmul fr3,fr6 */
    fr6 = fr6 * fr3;
    /* 8c07512e  fmov.s @r4,fr4 */
    fr4 = rdf32(r4);
    /* 8c075130  fmul fr3,fr5 */
    fr5 = fr5 * fr3;
    /* 8c075132  fmul fr3,fr4 */
    fr4 = fr4 * fr3;
    /* 8c075134  fmov.s fr4,@r5 */
    wrf32(r5, fr4);
    /* 8c075136  fmov.s fr5,@-r5 */
    r5 -= 4u;
    wrf32(r5, fr5);
    /* 8c075138  bt/s 0x8c07516e; 8c07513a  fmov.s fr6,@r11 */
    wrf32(r11, fr6);
    if (!t) {
        /* 8c07513c  mov.l @r9,r6 */
        r6 = rd32(r9);
        /* 8c07513e  mov r15,r5 */
        /* 8c075140  mov r12,r4 */
        /* 8c075142  add #24,r5 */
        r5 = r15 + 24u;
        /* 8c075144  add #28,r6 */
        r6 += 28u;
        /* 8c075146  fmov.s @r5+,fr9 */
        fr9 = rdf32(r5);
        r5 += 4u;
        /* 8c075148  fmov.s @r6+,fr10 */
        fr10 = rdf32(r6);
        r6 += 4u;
        /* 8c07514a  mov #4,r0 */
        r0 = 0x4u;
        /* 8c07514c  fmov.s @r4+,fr5 */
        fr5 = rdf32(r12);
        r4 = r12 + 4u;
        /* 8c07514e  fmov fr10,fr0 */
        fr0 = fr10;
        /* 8c075150  fmov.s @r6+,fr7 */
        fr7 = rdf32(r6);
        r6 += 4u;
        /* 8c075152  fmac fr0,fr9,fr5 */
        fr5 = sh4_fmac(fr0, fr9, fr5);
        /* 8c075154  fmov.s @r4+,fr6 */
        fr6 = rdf32(r4);
        r4 += 4u;
        /* 8c075156  fmov.s @r5+,fr11 */
        fr11 = rdf32(r5);
        r5 += 4u;
        /* 8c075158  fmov fr7,fr0 */
        fr0 = fr7;
        /* 8c07515a  fmov.s @r6,fr3 */
        fr3 = rdf32(r6);
        /* 8c07515c  fmac fr0,fr11,fr6 */
        fr6 = sh4_fmac(fr0, fr11, fr6);
        /* 8c07515e  fmov.s @r4,fr4 */
        /* 8c075160  fmov.s @r5,fr8 */
        /* 8c075162  fmov fr3,fr0 */
        /* 8c075164  fmac fr0,fr8,fr4 */
        fr4 = sh4_fmac(fr3, rdf32(r5), rdf32(r4));
        /* 8c075166  fmov.s fr3,@(r0,r15) */
        wrf32(r0 + r15, fr3);
        /* 8c075168  fmov.s fr4,@r4 */
        wrf32(r4, fr4);
        /* 8c07516a  fmov.s fr6,@-r4 */
        r4 -= 4u;
        wrf32(r4, fr6);
        /* 8c07516c  fmov.s fr5,@r12 */
        wrf32(r12, fr5);
    }
    /* 8c07516e  add #36,r15 */
    r15 += 36u;
    /* 8c075170  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c075172  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c075174  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c075176  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c075178  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c07517a  rts; 8c07517c  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
