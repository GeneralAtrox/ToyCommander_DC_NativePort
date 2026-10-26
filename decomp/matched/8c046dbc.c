#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }

u32 fn_8c046dbc(s32 param_r4, f32 param_r5, u32 param_r6, u32 param_r7, f32 param_fr4)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, pr = 0, arg_s7 = 0;
    f32 fr0 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r5 = f2u(param_r5);
    r6 = (u32)param_r6;
    r7 = (u32)param_r7;
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r11; (void)r12; (void)r13; (void)r15; (void)pr; (void)arg_s7; (void)fr0; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10;
    /* 8c046dbc  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c046dbe  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c046dc0  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c046dc2  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c046dc4  add #-120,r15 */
    r15 -= 120u;
    /* 8c046dc6  mov.l @(0x8c046f14),r13 */
    r13 = 0x8c0c78a0u;
    /* 8c046dc8  mov #8,r0 */
    r0 = 0x8u;
    /* 8c046dca  mov.l r4,@(4,r15) */
    wr32(r15 + 4u, r4);
    /* 8c046dcc  mov r7,r11 */
    r11 = r7;
    /* 8c046dce  mov.l r5,@(12,r15) */
    wr32(r15 + 12u, r5);
    /* 8c046dd0  mov.l r6,@r15 */
    wr32(r15, r6);
    /* 8c046dd2  fmov.s fr4,@(r0,r15) */
    wrf32(r0 + r15, fr4);
    /* 8c046dd4  mov.l @r13,r4 */
    /* 8c046dd6  mov.w @(0x8c046f0e),r0 */
    /* 8c046dd8  mov.l @(r0,r4),r4 */
    r4 = rd32(rd32(0x8c0c78a0u) + 0xccu);
    /* 8c046dda  mov.w @(0x8c046f10),r0 */
    /* 8c046ddc  mov.l @r4,r3 */
    /* 8c046dde  add #1,r3 */
    /* 8c046de0  mov.l r3,@r4 */
    wr32(r4, (rd32(r4) + 1u));
    /* 8c046de2  mov r15,r4 */
    r4 = r15;
    /* 8c046de4  mov.l @(4,r15),r2 */
    /* 8c046de6  mov.l @(r0,r2),r3 */
    r3 = rd32(rd32(r15 + 4u) + 0x108u);
    /* 8c046de8  mov.l r3,@(16,r15) */
    wr32(r15 + 16u, r3);
    /* 8c046dea  mov r3,r5 */
    r5 = r3;
    /* 8c046dec  mov.l @(0x8c046f18),r3 */
    /* 8c046dee  mov.l @(12,r15),r6 */
    r6 = rd32(r15 + 12u);
    /* 8c046df0  jsr @r3; 8c046df2  add #20,r4 */
    r4 += 20u;
    sh4_set_r(11, r11); sh4_set_r(13, r13);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.s[7] = 0;
    r0 = tc_call(0x8c0113b8u, &a);
    r13 = sh4_r(13);
    /* 8c046df4  mov.l @r15,r2 */
    /* 8c046df6  tst r2,r2 */
    /* 8c046df8  bt 0x8c046e0c */
    if (rd32(r15) != 0) {
        /* 8c046dfa  mov r15,r2 */
        /* 8c046dfc  add #56,r2 */
        r2 = r15 + 56u;
        /* 8c046dfe  mov.l @r2,r1 */
        r1 = rd32(r2);
        /* 8c046e00  mov.l @r15,r3 */
        r3 = rd32(r15);
        /* 8c046e02  mov.l @(4,r2),r0 */
        r0 = rd32(r2 + 4u);
        /* 8c046e04  mov.l r1,@r3 */
        wr32(r3, r1);
        /* 8c046e06  mov.l r0,@(4,r3) */
        wr32(r3 + 4u, r0);
        /* 8c046e08  mov.l @(8,r2),r1 */
        /* 8c046e0a  mov.l r1,@(8,r3) */
        wr32(r3 + 8u, rd32(r2 + 8u));
    }
    /* 8c046e0c  mov.l @(4,r15),r2 */
    r2 = rd32(r15 + 4u);
    /* 8c046e0e  mov r15,r3 */
    /* 8c046e10  mov #68,r0 */
    /* 8c046e12  mov r15,r1 */
    /* 8c046e14  add #56,r3 */
    r3 = r15 + 56u;
    /* 8c046e16  mov.l r2,@(r0,r15) */
    wr32(r15 + 0x44u, r2);
    /* 8c046e18  mov.l @(4,r3),r0 */
    r0 = rd32(r3 + 4u);
    /* 8c046e1a  add #72,r1 */
    r1 = r15 + 72u;
    /* 8c046e1c  mov.l @r3,r2 */
    r2 = rd32(r3);
    /* 8c046e1e  mov r15,r5 */
    /* 8c046e20  add #84,r5 */
    r5 = r15 + 84u;
    /* 8c046e22  mov.l r2,@r1 */
    wr32(r1, r2);
    /* 8c046e24  mov.l r0,@(4,r1) */
    wr32(r1 + 4u, r0);
    /* 8c046e26  mov #8,r0 */
    /* 8c046e28  mov.l @(8,r3),r2 */
    /* 8c046e2a  mov #0,r3 */
    /* 8c046e2c  mov.l r2,@(8,r1) */
    wr32(r1 + 8u, rd32(r3 + 8u));
    /* 8c046e2e  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x8u);
    /* 8c046e30  mov #96,r0 */
    r0 = 0x60u;
    /* 8c046e32  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c046e34  mov #8,r0 */
    /* 8c046e36  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x8u);
    /* 8c046e38  mov #100,r0 */
    r0 = 0x64u;
    /* 8c046e3a  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c046e3c  mov #116,r0 */
    /* 8c046e3e  mov.l r3,@(r0,r15) */
    wr32(r15 + 0x74u, 0x0u);
    /* 8c046e40  mov #52,r0 */
    /* 8c046e42  fmov.s @(r0,r15),fr5 */
    fr5 = rdf32(r15 + 0x34u);
    /* 8c046e44  mov #40,r0 */
    /* 8c046e46  fmov.s @(r0,r15),fr4 */
    fr4 = rdf32(r15 + 0x28u);
    /* 8c046e48  mov #28,r0 */
    /* 8c046e4a  fmov.s @(r0,r15),fr6 */
    fr6 = rdf32(r15 + 0x1cu);
    /* 8c046e4c  mov r5,r4 */
    /* 8c046e4e  add #8,r4 */
    r4 = r5 + 8u;
    /* 8c046e50  fmov.s fr5,@r4 */
    wrf32(r4, fr5);
    /* 8c046e52  mov r15,r12 */
    /* 8c046e54  fmov.s fr4,@-r4 */
    r4 -= 4u;
    wrf32(r4, fr4);
    /* 8c046e56  add #68,r12 */
    r12 = r15 + 68u;
    /* 8c046e58  mov.w @(0x8c046f0e),r0 */
    /* 8c046e5a  fmov.s fr6,@r5 */
    wrf32(r5, fr6);
    /* 8c046e5c  mov.l @r13,r4 */
    /* 8c046e5e  mov.l @(0x8c046f1c),r5 */
    /* 8c046e60  mov.l @(r0,r4),r4 */
    r4 = rd32(rd32(r13) + 0xccu);
    /* 8c046e62  mov.l @r4,r3 */
    /* 8c046e64  add #1,r3 */
    /* 8c046e66  mov.l r3,@r4 */
    wr32(r4, (rd32(r4) + 1u));
    /* 8c046e68  mov.l @r13,r2 */
    /* 8c046e6a  mov.l @(r0,r2),r13 */
    r13 = rd32(rd32(r13) + 0xccu);
    /* 8c046e6c  mov #68,r0 */
    /* 8c046e6e  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c046e70  mov #12,r2 */
    /* 8c046e72  mov.l r5,@-r15 */
    r15 -= 4u;
    wr32(r15, 0x8c046b2au);
    /* 8c046e74  mov.l @(r0,r13),r3 */
    r3 = rd32(r13 + 0x44u);
    /* 8c046e76  mov.l r3,@-r15 */
    r15 -= 4u;
    wr32(r15, r3);
    /* 8c046e78  mov #12,r3 */
    /* 8c046e7a  sub r2,r15 */
    r15 -= 0xcu;
    /* 8c046e7c  mov.l @(16,r12),r2 */
    r2 = rd32(r12 + 16u);
    /* 8c046e7e  mov.l @(20,r12),r1 */
    r1 = rd32(r12 + 20u);
    /* 8c046e80  mov.l r2,@r15 */
    wr32(r15, r2);
    /* 8c046e82  mov.l r1,@(4,r15) */
    wr32(r15 + 4u, r1);
    /* 8c046e84  mov.l @(24,r12),r2 */
    /* 8c046e86  mov.l r2,@(8,r15) */
    wr32(r15 + 8u, rd32(r12 + 24u));
    /* 8c046e88  sub r3,r15 */
    r15 -= 0xcu;
    /* 8c046e8a  mov.l @(4,r12),r3 */
    r3 = rd32(r12 + 4u);
    /* 8c046e8c  mov #28,r0 */
    /* 8c046e8e  mov.l @(8,r12),r2 */
    r2 = rd32(r12 + 8u);
    /* 8c046e90  mov.l r3,@r15 */
    wr32(r15, r3);
    /* 8c046e92  mov r13,r5 */
    /* 8c046e94  mov.l r2,@(4,r15) */
    wr32(r15 + 4u, r2);
    /* 8c046e96  mov r13,r4 */
    r4 = r13;
    /* 8c046e98  mov.l @(12,r12),r3 */
    r3 = rd32(r12 + 12u);
    /* 8c046e9a  add #48,r5 */
    r5 = r13 + 48u;
    /* 8c046e9c  mov.l r3,@(8,r15) */
    wr32(r15 + 8u, r3);
    /* 8c046e9e  fmov.s @(r0,r12),fr4 */
    fr4 = rdf32(r12 + 0x1cu);
    /* 8c046ea0  mov #64,r0 */
    /* 8c046ea2  mov.l @(0x8c046f20),r3 */
    /* 8c046ea4  mov.l @(60,r13),r6 */
    r6 = rd32(r13 + 60u);
    /* 8c046ea6  mov.l @(r0,r13),r7 */
    r7 = rd32(r13 + 0x40u);
    /* 8c046ea8  jsr @r3; 8c046eaa  add #12,r4 */
    r4 += 12u;
    sh4_set_r(12, r12); sh4_set_r(13, r13);
    arg_s7 = rd32(r15 + 28u);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr4;
    a.s[7] = arg_s7;
    r0 = tc_call(0x8c060808u, &a);
    r11 = sh4_r(11);
    /* 8c046eac  add #36,r15 */
    r15 += 36u;
    /* 8c046eae  mov #116,r0 */
    /* 8c046eb0  mov.l @(r0,r15),r2 */
    /* 8c046eb2  tst r2,r2 */
    /* 8c046eb4  bt 0x8c046eca */
    if (rd32(r15 + 0x74u) != 0) {
        /* 8c046eb6  mov r15,r3 */
        /* 8c046eb8  add #104,r3 */
        r3 = r15 + 104u;
        /* 8c046eba  mov.l @r3,r2 */
        r2 = rd32(r3);
        /* 8c046ebc  mov.l @(4,r3),r1 */
        r1 = rd32(r3 + 4u);
        /* 8c046ebe  mov.l r2,@r11 */
        wr32(r11, r2);
        /* 8c046ec0  mov.l r1,@(4,r11) */
        wr32(r11 + 4u, r1);
        /* 8c046ec2  mov.l @(8,r3),r2 */
        /* 8c046ec4  mov.l r2,@(8,r11) */
        wr32(r11 + 8u, rd32(r3 + 8u));
        /* 8c046ec6  bra 0x8c046f02; 8c046ec8  mov #1,r0 */
        r0 = 0x1u;
    } else {
        /* 8c046eca  mov r15,r5 */
        /* 8c046ecc  add #84,r5 */
        r5 = r15 + 84u;
        /* 8c046ece  mov r11,r4 */
        /* 8c046ed0  mov #96,r0 */
        /* 8c046ed2  mov r15,r2 */
        /* 8c046ed4  add #56,r2 */
        r2 = r15 + 56u;
        /* 8c046ed6  mov.l @r2,r3 */
        r3 = rd32(r2);
        /* 8c046ed8  mov r11,r6 */
        r6 = r11;
        /* 8c046eda  mov.l @(4,r2),r1 */
        r1 = rd32(r2 + 4u);
        /* 8c046edc  mov.l r3,@r11 */
        wr32(r11, r3);
        /* 8c046ede  mov.l r1,@(4,r11) */
        wr32(r11 + 4u, r1);
        /* 8c046ee0  mov.l @(8,r2),r3 */
        /* 8c046ee2  mov.l r3,@(8,r11) */
        wr32(r11 + 8u, rd32(r2 + 8u));
        /* 8c046ee4  fmov.s @r4+,fr7 */
        fr7 = rdf32(r11);
        r4 = r11 + 4u;
        /* 8c046ee6  fmov.s @r5+,fr8 */
        fr8 = rdf32(r5);
        r5 += 4u;
        /* 8c046ee8  fmov.s @r4+,fr6 */
        fr6 = rdf32(r4);
        r4 += 4u;
        /* 8c046eea  fmov.s @r5+,fr9 */
        fr9 = rdf32(r5);
        r5 += 4u;
        /* 8c046eec  fmov.s @(r0,r15),fr10 */
        fr10 = rdf32(r15 + 0x60u);
        /* 8c046eee  mov #0,r0 */
        r0 = 0x0u;
        /* 8c046ef0  fmov.s @r5,fr4 */
        fr4 = rdf32(r5);
        /* 8c046ef2  fmov.s @r4,fr5 */
        fr5 = rdf32(r4);
        /* 8c046ef4  fmov fr10,fr0 */
        fr0 = fr10;
        /* 8c046ef6  fmac fr0,fr9,fr6 */
        fr6 = sh4_fmac(fr0, fr9, fr6);
        /* 8c046ef8  fmac fr0,fr4,fr5 */
        fr5 = sh4_fmac(fr0, fr4, fr5);
        /* 8c046efa  fmac fr0,fr8,fr7 */
        fr7 = sh4_fmac(fr0, fr8, fr7);
        /* 8c046efc  fmov.s fr5,@r4 */
        wrf32(r4, fr5);
        /* 8c046efe  fmov.s fr6,@-r4 */
        r4 -= 4u;
        wrf32(r4, fr6);
        /* 8c046f00  fmov.s fr7,@r6 */
        wrf32(r6, fr7);
    }
    /* 8c046f02  add #120,r15 */
    r15 += 120u;
    /* 8c046f04  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c046f06  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c046f08  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c046f0a  rts; 8c046f0c  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return r0;
}
