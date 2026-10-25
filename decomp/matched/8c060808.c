#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

void fn_8c060808(u32 param_r4, u32 param_r5, u32 param_r6, u32 param_r7, u32 param_s7, f32 param_fr4)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0, fpul = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr12 = 0.0f, fr13 = 0.0f, fr14 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    (void)param_s7;
    r4 = (u32)param_r4;
    r5 = (u32)param_r5;
    r6 = (u32)param_r6;
    r7 = (u32)param_r7;
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fpul; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr12; (void)fr13; (void)fr14;
    /* 8c060808  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c06080a  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c06080c  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c06080e  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c060810  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c060812  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c060814  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c060816  mov.w @(0x8c060992),r0 */
    /* 8c060818  add r0,r15 */
    r15 += 0xffffff6cu;
    /* 8c06081a  mov #84,r0 */
    /* 8c06081c  mov r15,r3 */
    /* 8c06081e  mov.l r6,@(r0,r15) */
    wr32(r15 + 0x54u, r6);
    /* 8c060820  mov #80,r0 */
    /* 8c060822  mov.l r7,@(r0,r15) */
    wr32(r15 + 0x50u, r7);
    /* 8c060824  mov #96,r0 */
    /* 8c060826  add #68,r3 */
    /* 8c060828  mov r15,r2 */
    /* 8c06082a  mov.l r3,@(r0,r15) */
    wr32(r15 + 0x60u, (r15 + 68u));
    /* 8c06082c  mov #104,r0 */
    /* 8c06082e  add #64,r2 */
    /* 8c060830  mov r15,r1 */
    /* 8c060832  mov.l r2,@(r0,r15) */
    wr32(r15 + 0x68u, (r15 + 64u));
    /* 8c060834  mov #116,r0 */
    /* 8c060836  add #60,r1 */
    /* 8c060838  mov r15,r2 */
    /* 8c06083a  mov.l r1,@(r0,r15) */
    wr32(r15 + 0x74u, (r15 + 60u));
    /* 8c06083c  mov r15,r1 */
    /* 8c06083e  mov r15,r3 */
    /* 8c060840  mov r15,r10 */
    /* 8c060842  add #40,r2 */
    r2 = r15 + 40u;
    /* 8c060844  mov r15,r9 */
    /* 8c060846  add #56,r3 */
    r3 = r15 + 56u;
    /* 8c060848  mov r15,r8 */
    /* 8c06084a  mov #88,r0 */
    /* 8c06084c  add #36,r1 */
    r1 = r15 + 36u;
    /* 8c06084e  mov.l r3,@(r0,r15) */
    wr32(r15 + 0x58u, r3);
    /* 8c060850  mov.l r2,@(12,r15) */
    wr32(r15 + 12u, r2);
    /* 8c060852  add #52,r8 */
    r8 = r15 + 52u;
    /* 8c060854  mov.l r1,@(16,r15) */
    wr32(r15 + 16u, r1);
    /* 8c060856  add #44,r9 */
    r9 = r15 + 44u;
    /* 8c060858  add #48,r10 */
    r10 = r15 + 48u;
    /* 8c06085a  mov r15,r3 */
    /* 8c06085c  add #28,r3 */
    /* 8c06085e  mov #76,r0 */
    /* 8c060860  mov r15,r2 */
    /* 8c060862  mov.l r3,@(r0,r15) */
    wr32(r15 + 0x4cu, (r15 + 28u));
    /* 8c060864  add #24,r2 */
    r2 = r15 + 24u;
    /* 8c060866  mov.w @(0x8c060994),r0 */
    /* 8c060868  mov r15,r1 */
    /* 8c06086a  add #20,r1 */
    r1 = r15 + 20u;
    /* 8c06086c  mov r15,r3 */
    /* 8c06086e  mov.l r2,@(r0,r15) */
    wr32(r15 + 0x80u, r2);
    /* 8c060870  mov #72,r0 */
    /* 8c060872  mov.l r1,@(r0,r15) */
    wr32(r15 + 0x48u, r1);
    /* 8c060874  add #8,r3 */
    /* 8c060876  mov #112,r0 */
    /* 8c060878  mov r15,r2 */
    /* 8c06087a  mov.l r3,@(r0,r15) */
    wr32(r15 + 0x70u, (r15 + 8u));
    /* 8c06087c  add #4,r2 */
    /* 8c06087e  mov #120,r0 */
    /* 8c060880  mov r15,r1 */
    /* 8c060882  mov.l r2,@(r0,r15) */
    wr32(r15 + 0x78u, (r15 + 4u));
    /* 8c060884  mov #124,r0 */
    /* 8c060886  mov.l r1,@(r0,r15) */
    wr32(r15 + 0x7cu, r15);
    /* 8c060888  mov r15,r11 */
    /* 8c06088a  mov.w @(0x8c060996),r0 */
    r0 = 0x84u;
    /* 8c06088c  add #32,r11 */
    r11 = r15 + 32u;
    /* 8c06088e  mov.w @(0x8c060998),r12 */
    /* 8c060890  fmov.s fr4,@(r0,r15) */
    wrf32(r0 + r15, fr4);
    /* 8c060892  mov #92,r0 */
    /* 8c060894  mov.l r5,@(r0,r15) */
    wr32(r15 + 0x5cu, r5);
    /* 8c060896  mov #108,r0 */
    /* 8c060898  mov.l r4,@(r0,r15) */
    wr32(r15 + 0x6cu, r4);
    /* 8c06089a  mov.w @(0x8c06099a),r3 */
    /* 8c06089c  mov #100,r0 */
    /* 8c06089e  mov.l @(0x8c0609a0),r2 */
    /* 8c0608a0  add r15,r12 */
    r12 = 0xbcu + r15;
    /* 8c0608a2  add r15,r3 */
    /* 8c0608a4  mov.l r3,@(r0,r15) */
    wr32(r15 + 0x64u, (r15 + 0xb0u));
    /* 8c0608a6  jsr @r2; 8c0608a8  mov r12,r4 */
    r4 = r12;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12);
    a.r[0] = r12;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    r0 = tc_call(0x8c063588u, &a);
    fr12 = sh4_fr(12); fr13 = sh4_fr(13); fr14 = sh4_fr(14);
    /* 8c0608aa  mov.l @(0x8c0609a4),r3 */
    /* 8c0608ac  mov.w @(0x8c060996),r0 */
    r0 = 0x84u;
    /* 8c0608ae  jsr @r3; 8c0608b0  fmov.s @(r0,r15),fr4 */
    fr4 = rdf32(r0 + r15);
    a.r[0] = r4;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = fr4;
    a.fr[1] = 0;
    r0 = tc_call(0x8c0635e0u, &a);
    fr12 = sh4_fr(12); fr13 = sh4_fr(13); fr14 = sh4_fr(14);
    /* 8c0608b2  mov.l @(0x8c0609a8),r3 */
    /* 8c0608b4  mov #100,r0 */
    r0 = 0x64u;
    /* 8c0608b6  jsr @r3; 8c0608b8  mov.l @(r0,r15),r4 */
    r4 = rd32(r0 + r15);
    a.r[0] = r4;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    r0 = tc_call(0x8c0635e8u, &a);
    fr12 = sh4_fr(12); fr13 = sh4_fr(13); fr14 = sh4_fr(14);
    /* 8c0608ba  mov.l @(0x8c0609ac),r3 */
    /* 8c0608bc  mov #108,r0 */
    r0 = 0x6cu;
    /* 8c0608be  jsr @r3; 8c0608c0  mov.l @(r0,r15),r4 */
    r4 = rd32(r0 + r15);
    a.r[0] = r4;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    r0 = tc_call(0x8c063606u, &a);
    fr12 = sh4_fr(12); fr13 = sh4_fr(13); fr14 = sh4_fr(14);
    /* 8c0608c2  mov.l @(0x8c0609b0),r3 */
    /* 8c0608c4  mov #92,r0 */
    r0 = 0x5cu;
    /* 8c0608c6  jsr @r3; 8c0608c8  mov.l @(r0,r15),r4 */
    r4 = rd32(r0 + r15);
    a.r[0] = r4;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    r0 = tc_call(0x8c06363cu, &a);
    fr12 = sh4_fr(12); fr13 = sh4_fr(13); fr14 = sh4_fr(14);
    /* 8c0608ca  mov.l @(0x8c0609b4),r2 */
    /* 8c0608cc  jsr @r2; 8c0608ce  nop */
    a.r[0] = 0;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    r0 = tc_call(0x8c06366cu, &a);
    r11 = sh4_r(11); r12 = sh4_r(12); fr12 = sh4_fr(12); fr13 = sh4_fr(13); fr14 = sh4_fr(14);
    /* 8c0608d0  ftrc fr14,fpul */
    fpul = (u32)sh4_ftrc(fr14);
    /* 8c0608d2  mov #72,r0 */
    /* 8c0608d4  mov.l @(r0,r15),r3 */
    r3 = rd32(r15 + 0x48u);
    /* 8c0608d6  mov #0,r13 */
    r13 = 0x0u;
    /* 8c0608d8  mov.w @(0x8c060994),r0 */
    /* 8c0608da  sts fpul,r2 */
    r2 = fpul;
    /* 8c0608dc  ftrc fr13,fpul */
    fpul = (u32)sh4_ftrc(fr13);
    /* 8c0608de  mov.l r2,@r3 */
    wr32(r3, r2);
    /* 8c0608e0  sts fpul,r2 */
    r2 = fpul;
    /* 8c0608e2  ftrc fr12,fpul */
    fpul = (u32)sh4_ftrc(fr12);
    /* 8c0608e4  mov.l @(r0,r15),r3 */
    /* 8c0608e6  mov #76,r0 */
    /* 8c0608e8  mov.l r2,@r3 */
    wr32(rd32(r15 + 0x80u), r2);
    /* 8c0608ea  sts fpul,r2 */
    /* 8c0608ec  mov.l @(r0,r15),r3 */
    /* 8c0608ee  mov #124,r0 */
    /* 8c0608f0  mov.l r2,@r3 */
    wr32(rd32(r15 + 0x4cu), fpul);
    /* 8c0608f2  mov.l @(r0,r15),r3 */
    /* 8c0608f4  mov #120,r0 */
    /* 8c0608f6  mov.l r3,@r11 */
    wr32(r11, rd32(r15 + 0x7cu));
    /* 8c0608f8  mov.l @(r0,r15),r3 */
    /* 8c0608fa  mov #112,r0 */
    /* 8c0608fc  mov.l @(16,r15),r2 */
    /* 8c0608fe  mov.l r3,@r2 */
    wr32(rd32(r15 + 16u), rd32(r15 + 0x78u));
    /* 8c060900  mov.l @(r0,r15),r3 */
    /* 8c060902  mov #76,r0 */
    /* 8c060904  mov.l @(12,r15),r2 */
    /* 8c060906  mov.l r3,@r2 */
    wr32(rd32(r15 + 12u), rd32(r15 + 0x70u));
    /* 8c060908  mov #1,r3 */
    /* 8c06090a  mov.l r3,@(r0,r15) */
    wr32(r15 + 0x4cu, 0x1u);
    /* 8c06090c  mov #72,r0 */
    /* 8c06090e  mov #2,r2 */
    /* 8c060910  mov.l @(0x8c0609a0),r3 */
    /* 8c060912  mov.l r2,@(r0,r15) */
    wr32(r15 + 0x48u, 0x2u);
    /* 8c060914  jsr @r3; 8c060916  mov r12,r4 */
    r4 = r12;
    sh4_set_r(13, r13);
    a.r[0] = r12;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    r0 = tc_call(0x8c063588u, &a);
    fr12 = sh4_fr(12); fr13 = sh4_fr(13); fr14 = sh4_fr(14);
    /* 8c060918  mov.l @(0x8c0609b0),r3 */
    /* 8c06091a  mov #92,r0 */
    r0 = 0x5cu;
    /* 8c06091c  jsr @r3; 8c06091e  mov.l @(r0,r15),r4 */
    r4 = rd32(r0 + r15);
    a.r[0] = r4;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    r0 = tc_call(0x8c06363cu, &a);
    fr12 = sh4_fr(12); fr13 = sh4_fr(13); fr14 = sh4_fr(14);
    /* 8c060920  mov.l @(0x8c0609b8),r2 */
    /* 8c060922  jsr @r2; 8c060924  nop */
    a.r[0] = 0;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    r0 = tc_call(0x8c0636deu, &a);
    r12 = sh4_r(12); fr12 = sh4_fr(12); fr13 = sh4_fr(13); fr14 = sh4_fr(14);
    /* 8c060926  mov.l @(0x8c0609bc),r3 */
    /* 8c060928  jsr @r3; 8c06092a  mov r12,r4 */
    r4 = r12;
    a.r[0] = r12;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    r0 = tc_call(0x8c0635b8u, &a);
    fr12 = sh4_fr(12); fr13 = sh4_fr(13); fr14 = sh4_fr(14);
    /* 8c06092c  mov.l @(0x8c0609c0),r2 */
    /* 8c06092e  jsr @r2; 8c060930  nop */
    a.r[0] = r4;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    r0 = tc_call(0x8c0636a8u, &a);
    fr12 = sh4_fr(12); fr13 = sh4_fr(13); fr14 = sh4_fr(14);
    /* 8c060932  mov.l @(0x8c0609bc),r3 */
    /* 8c060934  mov.w @(0x8c06099c),r4 */
    r4 = 0x88u;
    /* 8c060936  jsr @r3; 8c060938  add r15,r4 */
    r4 += r15;
    a.r[0] = r4;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    r0 = tc_call(0x8c0635b8u, &a);
    r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r13 = sh4_r(13);
    /* 8c06093a  mov.w @(0x8c06099c),r3 */
    /* 8c06093c  mov #4,r0 */
    /* 8c06093e  mov.w @(0x8c06099c),r2 */
    /* 8c060940  add r15,r3 */
    /* 8c060942  add r15,r2 */
    /* 8c060944  fmov.s @r3,fr3 */
    /* 8c060946  fmov.s @(r0,r2),fr2 */
    /* 8c060948  fcmp/gt fr3,fr2 */
    /* 8c06094a  bf 0x8c060962 */
    if (rdf32((r15 + 0x88u) + 0x4u) > rdf32((r15 + 0x88u))) {
        /* 8c06094c  mov #76,r0 */
        /* 8c06094e  mov r13,r4 */
        r4 = r13;
        /* 8c060950  mov.l @(r0,r15),r13 */
        r13 = rd32(r15 + 0x4cu);
        /* 8c060952  mov #76,r0 */
        /* 8c060954  mov.l r4,@(r0,r15) */
        wr32(r15 + 0x4cu, r4);
        /* 8c060956  mov.l @(16,r15),r3 */
        r3 = rd32(r15 + 16u);
        /* 8c060958  mov.l @r11,r4 */
        r4 = rd32(r11);
        /* 8c06095a  mov.l @r3,r2 */
        /* 8c06095c  mov.l r2,@r11 */
        wr32(r11, rd32(r3));
        /* 8c06095e  mov.l @(16,r15),r3 */
        /* 8c060960  mov.l r4,@r3 */
        wr32(rd32(r15 + 16u), r4);
    }
    /* 8c060962  mov.w @(0x8c06099c),r0 */
    /* 8c060964  mov r13,r2 */
    /* 8c060966  mov.w @(0x8c06099c),r3 */
    /* 8c060968  shll2 r2 */
    /* 8c06096a  add r15,r0 */
    /* 8c06096c  fmov.s @(r0,r2),fr3 */
    fr3 = rdf32((r15 + 0x88u) + (r13 << 2));
    /* 8c06096e  mov #8,r0 */
    /* 8c060970  add r15,r3 */
    /* 8c060972  fmov.s @(r0,r3),fr2 */
    fr2 = rdf32((r15 + 0x88u) + 0x8u);
    /* 8c060974  fcmp/gt fr3,fr2 */
    /* 8c060976  bf 0x8c06098e */
    if (fr2 > fr3) {
        /* 8c060978  mov #72,r0 */
        /* 8c06097a  mov r13,r4 */
        r4 = r13;
        /* 8c06097c  mov.l @(r0,r15),r13 */
        r13 = rd32(r15 + 0x48u);
        /* 8c06097e  mov #72,r0 */
        /* 8c060980  mov.l r4,@(r0,r15) */
        wr32(r15 + 0x48u, r4);
        /* 8c060982  mov.l @(12,r15),r3 */
        r3 = rd32(r15 + 12u);
        /* 8c060984  mov.l @r11,r4 */
        r4 = rd32(r11);
        /* 8c060986  mov.l @r3,r2 */
        /* 8c060988  mov.l r2,@r11 */
        wr32(r11, rd32(r3));
        /* 8c06098a  mov.l @(12,r15),r3 */
        /* 8c06098c  mov.l r4,@r3 */
        wr32(rd32(r15 + 12u), r4);
    }
    /* 8c06098e  bra 0x8c0609c4; 8c060990  nop */
    /* 8c0609c4  mova @(0x8c060b00),r0 */
    /* 8c0609c6  mov.w @(0x8c060af6),r2 */
    /* 8c0609c8  fmov.s @r0,fr5 */
    fr5 = rdf32(0x8c060b00u);
    /* 8c0609ca  mov #76,r0 */
    /* 8c0609cc  mov.l @(r0,r15),r3 */
    r3 = rd32(r15 + 0x4cu);
    /* 8c0609ce  add r15,r2 */
    r2 = 0x88u + r15;
    /* 8c0609d0  mov.l @(0x8c060b04),r11 */
    r11 = 0x8c0a0ee4u;
    /* 8c0609d2  shll2 r13 */
    r13 <<= 2;
    /* 8c0609d4  shll2 r3 */
    r3 <<= 2;
    /* 8c0609d6  add r3,r2 */
    r2 += r3;
    /* 8c0609d8  mov.l r3,@(12,r15) */
    wr32(r15 + 12u, r3);
    /* 8c0609da  mov.l r13,@(16,r15) */
    wr32(r15 + 16u, r13);
    /* 8c0609dc  fmov.s @r2,fr3 */
    /* 8c0609de  fcmp/gt fr5,fr3 */
    t = rdf32(r2) > fr5;
    /* 8c0609e0  bf/s 0x8c0609fc; 8c0609e2  fldi0 fr4 */
    fr4 = 0.0f;
    if (!t) {
        /* 8c0609fc  fmov.s fr4,@r8 */
        wrf32(r8, fr4);
        /* 8c0609fe  fmov.s @r11,fr3 */
        fr3 = rdf32(r11);
        /* 8c060a00  fmov.s fr3,@r9 */
        wrf32(r9, fr3);
    } else {
        /* 8c0609e4  mov.w @(0x8c060af6),r2 */
        /* 8c0609e6  mov.w @(0x8c060af6),r1 */
        /* 8c0609e8  add r15,r2 */
        r2 = 0x88u + r15;
        /* 8c0609ea  mov.l @(16,r15),r0 */
        r0 = rd32(r15 + 16u);
        /* 8c0609ec  add r3,r2 */
        r2 += r3;
        /* 8c0609ee  add r15,r1 */
        /* 8c0609f0  fmov.s @r2,fr2 */
        /* 8c0609f2  fmov.s @(r0,r1),fr3 */
        /* 8c0609f4  fdiv fr2,fr3 */
        fr3 = rdf32(r0 + (r15 + 0x88u)) / rdf32(r2);
        /* 8c0609f6  fmov.s fr3,@r8 */
        wrf32(r8, fr3);
        /* 8c0609f8  bra 0x8c060a02; 8c0609fa  fmov.s fr4,@r9 */
        wrf32(r9, fr4);
    }
    /* 8c060a02  mov #72,r0 */
    /* 8c060a04  mov.l @(r0,r15),r13 */
    /* 8c060a06  mov.w @(0x8c060af6),r0 */
    /* 8c060a08  shll2 r13 */
    r13 = rd32(r15 + 0x48u) << 2;
    /* 8c060a0a  add r15,r0 */
    /* 8c060a0c  fmov.s @(r0,r13),fr3 */
    fr3 = rdf32((r15 + 0x88u) + r13);
    /* 8c060a0e  fcmp/gt fr5,fr3 */
    /* 8c060a10  bf 0x8c060a2c */
    if (!(fr3 > fr5)) {
        /* 8c060a2c  mov #88,r0 */
        /* 8c060a2e  mov.l @(r0,r15),r2 */
        r2 = rd32(r15 + 0x58u);
        /* 8c060a30  fmov.s fr4,@r2 */
        wrf32(r2, fr4);
        /* 8c060a32  fmov.s @r11,fr3 */
        fr3 = rdf32(r11);
        /* 8c060a34  fmov.s fr3,@r10 */
        wrf32(r10, fr3);
    } else {
        /* 8c060a12  mov #88,r0 */
        /* 8c060a14  mov.w @(0x8c060af6),r3 */
        /* 8c060a16  mov.l @(r0,r15),r2 */
        r2 = rd32(r15 + 0x58u);
        /* 8c060a18  mov.l @(16,r15),r0 */
        /* 8c060a1a  add r15,r3 */
        /* 8c060a1c  fmov.s @(r0,r3),fr3 */
        /* 8c060a1e  mov.w @(0x8c060af6),r0 */
        /* 8c060a20  add r15,r0 */
        /* 8c060a22  fmov.s @(r0,r13),fr2 */
        /* 8c060a24  fdiv fr2,fr3 */
        fr3 = rdf32(rd32(r15 + 16u) + (r15 + 0x88u)) / rdf32((r15 + 0x88u) + r13);
        /* 8c060a26  fmov.s fr3,@r2 */
        wrf32(r2, fr3);
        /* 8c060a28  bra 0x8c060a36; 8c060a2a  fmov.s fr4,@r10 */
        wrf32(r10, fr4);
    }
    /* 8c060a36  mov.l @(0x8c060b08),r3 */
    /* 8c060a38  mov #100,r0 */
    r0 = 0x64u;
    /* 8c060a3a  jsr @r3; 8c060a3c  mov.l @(r0,r15),r4 */
    r4 = rd32(r0 + r15);
    sh4_set_r(11, r11); sh4_set_r(13, r13);
    a.r[0] = r4;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    r0 = tc_call(0x8c063588u, &a);
    fr12 = sh4_fr(12); fr13 = sh4_fr(13); fr14 = sh4_fr(14);
    /* 8c060a3e  mov.l @(0x8c060b0c),r3 */
    /* 8c060a40  mov #108,r0 */
    r0 = 0x6cu;
    /* 8c060a42  jsr @r3; 8c060a44  mov.l @(r0,r15),r4 */
    r4 = rd32(r0 + r15);
    a.r[0] = r4;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    r0 = tc_call(0x8c063606u, &a);
    fr12 = sh4_fr(12); fr13 = sh4_fr(13); fr14 = sh4_fr(14);
    /* 8c060a46  mov.l @(0x8c060b10),r3 */
    /* 8c060a48  mov #92,r0 */
    r0 = 0x5cu;
    /* 8c060a4a  jsr @r3; 8c060a4c  mov.l @(r0,r15),r4 */
    r4 = rd32(r0 + r15);
    a.r[0] = r4;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    r0 = tc_call(0x8c06363cu, &a);
    fr14 = sh4_fr(14);
    /* 8c060a4e  mov #124,r0 */
    /* 8c060a50  mov.l @(0x8c060b14),r3 */
    /* 8c060a52  mov.l @(r0,r15),r2 */
    r2 = rd32(r15 + 0x7cu);
    /* 8c060a54  mov.l r2,@-r15 */
    r15 -= 4u;
    wr32(r15, r2);
    /* 8c060a56  jsr @r3; 8c060a58  fmov fr14,fr4 */
    fr4 = fr14;
    a.r[0] = 0;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = fr4;
    a.fr[1] = 0;
    r0 = tc_call(0x8c068140u, &a);
    fr0 = u2f(r0);
    fr13 = sh4_fr(13);
    /* 8c060a5a  ftrc fr0,fpul */
    fpul = (u32)sh4_ftrc(fr0);
    /* 8c060a5c  mov.w @(0x8c060af8),r0 */
    r0 = 0x8cu;
    /* 8c060a5e  fmov.s fr0,@(r0,r15) */
    wrf32(r0 + r15, fr0);
    /* 8c060a60  mov #120,r0 */
    /* 8c060a62  mov.l @r15+,r1 */
    r1 = rd32(r15);
    r15 += 4u;
    /* 8c060a64  sts fpul,r3 */
    /* 8c060a66  mov.l r3,@r1 */
    wr32(r1, fpul);
    /* 8c060a68  mov.l @(r0,r15),r2 */
    r2 = rd32(r15 + 0x78u);
    /* 8c060a6a  mov.l @(0x8c060b14),r3 */
    /* 8c060a6c  mov.l r2,@-r15 */
    r15 -= 4u;
    wr32(r15, r2);
    /* 8c060a6e  jsr @r3; 8c060a70  fmov fr13,fr4 */
    fr4 = fr13;
    a.r[0] = 0;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = fr4;
    a.fr[1] = 0;
    r0 = tc_call(0x8c068140u, &a);
    fr0 = u2f(r0);
    fr12 = sh4_fr(12);
    /* 8c060a72  ftrc fr0,fpul */
    fpul = (u32)sh4_ftrc(fr0);
    /* 8c060a74  mov.w @(0x8c060afa),r0 */
    r0 = 0x90u;
    /* 8c060a76  fmov.s fr0,@(r0,r15) */
    wrf32(r0 + r15, fr0);
    /* 8c060a78  mov #112,r0 */
    /* 8c060a7a  mov.l @r15+,r1 */
    r1 = rd32(r15);
    r15 += 4u;
    /* 8c060a7c  sts fpul,r3 */
    /* 8c060a7e  mov.l r3,@r1 */
    wr32(r1, fpul);
    /* 8c060a80  mov.l @(r0,r15),r2 */
    r2 = rd32(r15 + 0x70u);
    /* 8c060a82  mov.l @(0x8c060b14),r3 */
    /* 8c060a84  mov.l r2,@-r15 */
    r15 -= 4u;
    wr32(r15, r2);
    /* 8c060a86  jsr @r3; 8c060a88  fmov fr12,fr4 */
    fr4 = fr12;
    a.r[0] = 0;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = fr4;
    a.fr[1] = 0;
    r0 = tc_call(0x8c068140u, &a);
    fr0 = u2f(r0);
    fr12 = sh4_fr(12); fr13 = sh4_fr(13); fr14 = sh4_fr(14);
    /* 8c060a8a  ftrc fr0,fpul */
    fpul = (u32)sh4_ftrc(fr0);
    /* 8c060a8c  mov.w @(0x8c060afc),r0 */
    r0 = 0x94u;
    /* 8c060a8e  mov.w @(0x8c060af6),r4 */
    r4 = 0x88u;
    /* 8c060a90  fmov.s fr0,@(r0,r15) */
    wrf32(r0 + r15, fr0);
    /* 8c060a92  mov.l @r15+,r1 */
    r1 = rd32(r15);
    r15 += 4u;
    /* 8c060a94  sts fpul,r3 */
    /* 8c060a96  mov.l r3,@r1 */
    wr32(r1, fpul);
    /* 8c060a98  mov.l @(0x8c060b0c),r3 */
    /* 8c060a9a  jsr @r3; 8c060a9c  add r15,r4 */
    r4 += r15;
    a.r[0] = r4;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    r0 = tc_call(0x8c063606u, &a);
    fr12 = sh4_fr(12); fr13 = sh4_fr(13); fr14 = sh4_fr(14);
    /* 8c060a9e  mov.l @(0x8c060b18),r2 */
    /* 8c060aa0  mov.w @(0x8c060af6),r4 */
    r4 = 0x88u;
    /* 8c060aa2  jsr @r2; 8c060aa4  add r15,r4 */
    r4 += r15;
    a.r[0] = r4;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    r0 = tc_call(0x8c0635b8u, &a);
    r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13); fr12 = sh4_fr(12); fr13 = sh4_fr(13); fr14 = sh4_fr(14);
    /* 8c060aa6  mov.w @(0x8c060af6),r0 */
    /* 8c060aa8  mov.l @(16,r15),r3 */
    r3 = rd32(r15 + 16u);
    /* 8c060aaa  add r15,r0 */
    /* 8c060aac  fmov.s @(r0,r3),fr4 */
    fr4 = rdf32((r15 + 0x88u) + r3);
    /* 8c060aae  mov r3,r0 */
    /* 8c060ab0  nop */
    /* 8c060ab2  fmov.s @(r0,r12),fr3 */
    /* 8c060ab4  fldi0 fr2 */
    /* 8c060ab6  fcmp/gt fr3,fr2 */
    t = (0.0f) > rdf32(r3 + r12);
    /* 8c060ab8  bt/s 0x8c060acc; 8c060aba  mov #-1,r4 */
    r4 = 0xffffffffu;
    if (t) {
        /* 8c060acc  mov #116,r0 */
        /* 8c060ace  mov.l @(r0,r15),r2 */
        /* 8c060ad0  mov.l r4,@r2 */
        wr32(rd32(r15 + 0x74u), r4);
    } else {
        /* 8c060abc  mov #116,r0 */
        /* 8c060abe  fmov fr4,fr3 */
        fr3 = fr4;
        /* 8c060ac0  mov.l @(r0,r15),r2 */
        r2 = rd32(r15 + 0x74u);
        /* 8c060ac2  mov #1,r3 */
        /* 8c060ac4  fldi1 fr4 */
        fr4 = 1.0f;
        /* 8c060ac6  mov.l r3,@r2 */
        wr32(r2, 0x1u);
        /* 8c060ac8  bra 0x8c060ad2; 8c060aca  fsub fr3,fr4 */
        fr4 = fr4 - fr3;
    }
    /* 8c060ad2  mov.w @(0x8c060af6),r0 */
    /* 8c060ad4  mov.l @(12,r15),r3 */
    r3 = rd32(r15 + 12u);
    /* 8c060ad6  add r15,r0 */
    /* 8c060ad8  fmov.s @(r0,r3),fr5 */
    fr5 = rdf32((r15 + 0x88u) + r3);
    /* 8c060ada  mov r3,r0 */
    /* 8c060adc  nop */
    /* 8c060ade  fmov.s @(r0,r12),fr3 */
    /* 8c060ae0  fldi0 fr2 */
    /* 8c060ae2  fcmp/gt fr3,fr2 */
    /* 8c060ae4  bt 0x8c060b1c */
    if ((0.0f) > rdf32(r3 + r12)) {
        /* 8c060b1c  mov #104,r0 */
        /* 8c060b1e  mov.l @(r0,r15),r2 */
        /* 8c060b20  mov.l r4,@r2 */
        wr32(rd32(r15 + 0x68u), r4);
    } else {
        /* 8c060ae6  mov #104,r0 */
        /* 8c060ae8  fmov fr5,fr3 */
        fr3 = fr5;
        /* 8c060aea  mov.l @(r0,r15),r2 */
        r2 = rd32(r15 + 0x68u);
        /* 8c060aec  mov #1,r3 */
        /* 8c060aee  fldi1 fr5 */
        fr5 = 1.0f;
        /* 8c060af0  mov.l r3,@r2 */
        wr32(r2, 0x1u);
        /* 8c060af2  bra 0x8c060b22; 8c060af4  fsub fr3,fr5 */
        fr5 = fr5 - fr3;
    }
    /* 8c060b22  fmov.s @r9,fr2 */
    /* 8c060b24  fmov.s @r11,fr3 */
    /* 8c060b26  fcmp/eq fr3,fr2 */
    /* 8c060b28  bt 0x8c060b32 */
    if (rdf32(r9) != rdf32(r11)) {
        /* 8c060b2a  fmov.s @r8,fr3 */
        /* 8c060b2c  fmul fr5,fr3 */
        /* 8c060b2e  fsub fr4,fr3 */
        fr3 = (rdf32(r8) * fr5) - fr4;
        /* 8c060b30  fmov.s fr3,@r9 */
        wrf32(r9, fr3);
    }
    /* 8c060b32  mov.w @(0x8c060c3a),r0 */
    /* 8c060b34  add r15,r0 */
    /* 8c060b36  fmov.s @(r0,r13),fr5 */
    fr5 = rdf32((r15 + 0x88u) + r13);
    /* 8c060b38  mov r13,r0 */
    /* 8c060b3a  nop */
    /* 8c060b3c  fmov.s @(r0,r12),fr3 */
    /* 8c060b3e  fldi0 fr2 */
    /* 8c060b40  fcmp/gt fr3,fr2 */
    /* 8c060b42  bt 0x8c060b54 */
    if ((0.0f) > rdf32(r13 + r12)) {
        /* 8c060b54  mov #96,r0 */
        /* 8c060b56  mov.l @(r0,r15),r2 */
        /* 8c060b58  mov.l r4,@r2 */
        wr32(rd32(r15 + 0x60u), r4);
    } else {
        /* 8c060b44  mov #96,r0 */
        /* 8c060b46  fmov fr5,fr3 */
        fr3 = fr5;
        /* 8c060b48  mov.l @(r0,r15),r2 */
        r2 = rd32(r15 + 0x60u);
        /* 8c060b4a  mov #1,r3 */
        /* 8c060b4c  fldi1 fr5 */
        fr5 = 1.0f;
        /* 8c060b4e  mov.l r3,@r2 */
        wr32(r2, 0x1u);
        /* 8c060b50  bra 0x8c060b5a; 8c060b52  fsub fr3,fr5 */
        fr5 = fr5 - fr3;
    }
    /* 8c060b5a  fmov.s @r10,fr2 */
    /* 8c060b5c  fmov.s @r11,fr3 */
    /* 8c060b5e  fcmp/eq fr3,fr2 */
    /* 8c060b60  bt 0x8c060b6e */
    if (rdf32(r10) != rdf32(r11)) {
        /* 8c060b62  mov #88,r0 */
        /* 8c060b64  mov.l @(r0,r15),r2 */
        /* 8c060b66  fmov.s @r2,fr3 */
        /* 8c060b68  fmul fr5,fr3 */
        /* 8c060b6a  fsub fr4,fr3 */
        fr3 = (rdf32(rd32(r15 + 0x58u)) * fr5) - fr4;
        /* 8c060b6c  fmov.s fr3,@r10 */
        wrf32(r10, fr3);
    }
    /* 8c060b6e  mov.l @r15,r3 */
    r3 = rd32(r15);
    /* 8c060b70  mov.l @(4,r15),r2 */
    r2 = rd32(r15 + 4u);
    /* 8c060b72  cmp/pz r3 */
    /* 8c060b74  movt r0 */
    r0 = ((s32)r3 >= 0);
    /* 8c060b76  cmp/pz r2 */
    t = (s32)r2 >= 0;
    /* 8c060b78  mov.l @(8,r15),r2 */
    r2 = rd32(r15 + 8u);
    /* 8c060b7a  movt r3 */
    r3 = t;
    /* 8c060b7c  and r3,r0 */
    r0 &= r3;
    /* 8c060b7e  cmp/pz r2 */
    /* 8c060b80  movt r3 */
    r3 = ((s32)r2 >= 0);
    /* 8c060b82  tst r3,r0 */
    /* 8c060b84  bf 0x8c060b8a */
    if ((r0 & r3) != 0) {
        /* 8c060b8a  mov #84,r0 */
        /* 8c060b8c  mov.l @r15,r2 */
        r2 = rd32(r15);
        /* 8c060b8e  mov.l @(r0,r15),r3 */
        r3 = rd32(r15 + 0x54u);
        /* 8c060b90  mov r15,r1 */
        /* 8c060b92  add #80,r1 */
        r1 = r15 + 80u;
        /* 8c060b94  cmp/ge r3,r2 */
        t = (s32)r2 >= (s32)r3;
        /* 8c060b96  mov.l @(4,r15),r2 */
        r2 = rd32(r15 + 4u);
        /* 8c060b98  mov.l @r1,r1 */
        r1 = rd32(r1);
        /* 8c060b9a  movt r0 */
        /* 8c060b9c  xor #0x01,r0 */
        r0 = t ^ 0x01u;
        /* 8c060b9e  mov.l @(8,r15),r3 */
        r3 = rd32(r15 + 8u);
        /* 8c060ba0  cmp/ge r1,r2 */
        /* 8c060ba2  movt r2 */
        /* 8c060ba4  add #-1,r2 */
        /* 8c060ba6  neg r2,r2 */
        r2 = 0u - ((u32)(((s32)r2 >= (s32)r1)) - 1u);
        /* 8c060ba8  and r2,r0 */
        r0 &= r2;
        /* 8c060baa  mov.w @(0x8c060c3c),r2 */
        /* 8c060bac  add r15,r2 */
        /* 8c060bae  mov.l @r2,r2 */
        /* 8c060bb0  cmp/ge r2,r3 */
        /* 8c060bb2  movt r3 */
        /* 8c060bb4  add #-1,r3 */
        r3 = (u32)(((s32)r3 >= (s32)rd32((r15 + 0xc8u)))) - 1u;
        /* 8c060bb6  neg r3,r3 */
        /* 8c060bb8  tst r3,r0 */
        /* 8c060bba  bt 0x8c060ca0 */
        if ((r0 & (0u - r3)) != 0) {
            do {
                /* 8c060bbc  mov.w @(0x8c060c3e),r0 */
                /* 8c060bbe  mov.l @(4,r15),r5 */
                r5 = rd32(r15 + 4u);
                /* 8c060bc0  mov.l @(r0,r15),r2 */
                r2 = rd32(r15 + 0xccu);
                /* 8c060bc2  mov.w @(0x8c060c40),r0 */
                /* 8c060bc4  mov.l @(8,r15),r6 */
                r6 = rd32(r15 + 8u);
                /* 8c060bc6  mov.l @(r0,r15),r7 */
                r7 = rd32(r15 + 0xd0u);
                /* 8c060bc8  jsr @r2; 8c060bca  mov.l @r15,r4 */
                r4 = rd32(r15);
                sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = r6;
                a.r[3] = r7;
                a.fr[0] = fr4;
                a.fr[1] = fr5;
                r0 = tc_call(r2, &a);
                r13 = sh4_r(13); fr12 = sh4_fr(12); fr13 = sh4_fr(13); fr14 = sh4_fr(14);
                /* 8c060bcc  tst r0,r0 */
                /* 8c060bce  bt 0x8c060ca0 */
                /* 8c060bd0  mov.l @r15,r3 */
                /* 8c060bd2  mov.l @(20,r15),r2 */
                /* 8c060bd4  cmp/eq r2,r3 */
                /* 8c060bd6  bf 0x8c060be8 */
                /* 8c060bd8  mov.l @(4,r15),r1 */
                /* 8c060bda  mov.l @(24,r15),r3 */
                /* 8c060bdc  cmp/eq r3,r1 */
                /* 8c060bde  bf 0x8c060be8 */
                /* 8c060be0  mov.l @(8,r15),r0 */
                /* 8c060be2  mov.l @(28,r15),r1 */
                /* 8c060be4  cmp/eq r1,r0 */
                /* 8c060be6  bt 0x8c060ca0 */
                if (r0 == 0 || (rd32(r15) == rd32(r15 + 20u) && rd32(r15 + 4u) == rd32(r15 + 24u) && rd32(r15 + 8u) == rd32(r15 + 28u))) break;
                /* 8c060be8  mov #68,r0 */
                /* 8c060bea  mov r15,r4 */
                /* 8c060bec  mov.l @(r0,r15),r6 */
                r6 = rd32(r15 + 0x44u);
                /* 8c060bee  add #44,r4 */
                r4 = r15 + 44u;
                /* 8c060bf0  mov #64,r0 */
                /* 8c060bf2  fmov.s @r4,fr2 */
                fr2 = rdf32(r4);
                /* 8c060bf4  mov.l @(r0,r15),r11 */
                r11 = rd32(r15 + 0x40u);
                /* 8c060bf6  mov #56,r0 */
                /* 8c060bf8  fldi0 fr3 */
                fr3 = 0.0f;
                /* 8c060bfa  fcmp/gt fr2,fr3 */
                t = fr3 > fr2;
                /* 8c060bfc  fmov.s @(r0,r15),fr4 */
                fr4 = rdf32(r15 + 0x38u);
                /* 8c060bfe  mov #52,r0 */
                /* 8c060c00  mov r15,r5 */
                /* 8c060c02  mov.l @(60,r15),r7 */
                r7 = rd32(r15 + 60u);
                /* 8c060c04  mov.l @(36,r15),r12 */
                r12 = rd32(r15 + 36u);
                /* 8c060c06  add #48,r5 */
                r5 = r15 + 48u;
                /* 8c060c08  fmov.s @(r0,r15),fr5 */
                fr5 = rdf32(r15 + 0x34u);
                /* 8c060c0a  mov.l @(40,r15),r10 */
                r10 = rd32(r15 + 40u);
                /* 8c060c0c  bt/s 0x8c060c16; 8c060c0e  mov.l @(32,r15),r13 */
                r13 = rd32(r15 + 32u);
                /* 8c060c10  fmov.s @r5,fr2 */
                /* 8c060c12  fcmp/gt fr2,fr3 */
                /* 8c060c14  bf 0x8c060c42 */
                if (t || fr3 > rdf32(r5)) {
                    /* 8c060c16  fmov.s @r4,fr2 */
                    /* 8c060c18  fmov.s @r5,fr3 */
                    /* 8c060c1a  fcmp/gt fr2,fr3 */
                    /* 8c060c1c  bf 0x8c060c2c */
                    if (!(rdf32(r5) > rdf32(r4))) {
                        /* 8c060c2c  mov.l @r10,r2 */
                        /* 8c060c2e  add r6,r2 */
                        /* 8c060c30  mov.l r2,@r10 */
                        wr32(r10, (rd32(r10) + r6));
                        /* 8c060c32  fmov.s @r5,fr3 */
                        /* 8c060c34  fadd fr4,fr3 */
                        fr3 = rdf32(r5) + fr4;
                        /* 8c060c36  bra 0x8c060c56; 8c060c38  fmov.s fr3,@r5 */
                        wrf32(r5, fr3);
                    } else {
                        /* 8c060c1e  mov.l @r12,r2 */
                        /* 8c060c20  add r11,r2 */
                        /* 8c060c22  mov.l r2,@r12 */
                        wr32(r12, (rd32(r12) + r11));
                        /* 8c060c24  fmov.s @r4,fr3 */
                        /* 8c060c26  fadd fr5,fr3 */
                        fr3 = rdf32(r4) + fr5;
                        /* 8c060c28  bra 0x8c060c56; 8c060c2a  fmov.s fr3,@r4 */
                        wrf32(r4, fr3);
                    }
                } else {
                    /* 8c060c42  fldi1 fr3 */
                    fr3 = 1.0f;
                    /* 8c060c44  mov.l @r13,r2 */
                    /* 8c060c46  add r7,r2 */
                    /* 8c060c48  mov.l r2,@r13 */
                    wr32(r13, (rd32(r13) + r7));
                    /* 8c060c4a  fmov.s @r4,fr2 */
                    /* 8c060c4c  fsub fr3,fr2 */
                    fr2 = rdf32(r4) - fr3;
                    /* 8c060c4e  fmov.s fr2,@r4 */
                    wrf32(r4, fr2);
                    /* 8c060c50  fmov.s @r5,fr1 */
                    /* 8c060c52  fsub fr3,fr1 */
                    fr1 = rdf32(r5) - fr3;
                    /* 8c060c54  fmov.s fr1,@r5 */
                    wrf32(r5, fr1);
                }
                /* 8c060c56  mov.l @r15,r3 */
                r3 = rd32(r15);
                /* 8c060c58  mov.l @(4,r15),r2 */
                r2 = rd32(r15 + 4u);
                /* 8c060c5a  cmp/pz r3 */
                /* 8c060c5c  movt r0 */
                r0 = ((s32)r3 >= 0);
                /* 8c060c5e  cmp/pz r2 */
                t = (s32)r2 >= 0;
                /* 8c060c60  mov.l @(8,r15),r2 */
                r2 = rd32(r15 + 8u);
                /* 8c060c62  movt r3 */
                r3 = t;
                /* 8c060c64  and r3,r0 */
                r0 &= r3;
                /* 8c060c66  cmp/pz r2 */
                /* 8c060c68  movt r3 */
                r3 = ((s32)r2 >= 0);
                /* 8c060c6a  tst r3,r0 */
                /* 8c060c6c  bt 0x8c060ca0 */
                if ((r0 & r3) == 0) break;
                /* 8c060c6e  mov #84,r0 */
                /* 8c060c70  mov.l @r15,r2 */
                r2 = rd32(r15);
                /* 8c060c72  mov.l @(r0,r15),r3 */
                r3 = rd32(r15 + 0x54u);
                /* 8c060c74  mov r15,r1 */
                /* 8c060c76  add #80,r1 */
                r1 = r15 + 80u;
                /* 8c060c78  cmp/ge r3,r2 */
                t = (s32)r2 >= (s32)r3;
                /* 8c060c7a  mov.l @(4,r15),r2 */
                r2 = rd32(r15 + 4u);
                /* 8c060c7c  mov.l @r1,r1 */
                r1 = rd32(r1);
                /* 8c060c7e  movt r0 */
                /* 8c060c80  xor #0x01,r0 */
                r0 = t ^ 0x01u;
                /* 8c060c82  mov.l @(8,r15),r3 */
                r3 = rd32(r15 + 8u);
                /* 8c060c84  cmp/ge r1,r2 */
                /* 8c060c86  movt r2 */
                /* 8c060c88  add #-1,r2 */
                /* 8c060c8a  neg r2,r2 */
                r2 = 0u - ((u32)(((s32)r2 >= (s32)r1)) - 1u);
                /* 8c060c8c  and r2,r0 */
                r0 &= r2;
                /* 8c060c8e  mov.w @(0x8c060cb4),r2 */
                /* 8c060c90  add r15,r2 */
                /* 8c060c92  mov.l @r2,r2 */
                /* 8c060c94  cmp/ge r2,r3 */
                /* 8c060c96  movt r3 */
                /* 8c060c98  add #-1,r3 */
                r3 = (u32)(((s32)r3 >= (s32)rd32((r15 + 0xc8u)))) - 1u;
                /* 8c060c9a  neg r3,r3 */
                /* 8c060c9c  tst r3,r0 */
                /* 8c060c9e  bf 0x8c060bbc */
            } while ((r0 & (0u - r3)) != 0);
        }
    } else {
        /* 8c060b86  bra 0x8c060ca0; 8c060b88  nop */
    }
    /* 8c060ca0  mov.w @(0x8c060cb6),r1 */
    /* 8c060ca2  add r1,r15 */
    r15 += 0x94u;
    /* 8c060ca4  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c060ca6  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c060ca8  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c060caa  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c060cac  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c060cae  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c060cb0  rts; 8c060cb2  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
