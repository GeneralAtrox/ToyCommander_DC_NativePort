#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

void fn_8c042920(s32 param_2)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r15 = 0, pr = 0;
    f32 fr0 = 0.0f, fr4 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_2;
    r7 = sh4_r(7);
    r8 = sh4_r(8);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r15; (void)pr; (void)fr0; (void)fr4;
    /* 8c042920  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c042922  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c042924  add #-88,r15 */
    r15 -= 88u;
    /* 8c042926  mov r15,r3 */
    /* 8c042928  add #84,r3 */
    /* 8c04292a  mov.l r4,@r3 */
    wr32((r15 + 84u), r4);
    /* 8c04292c  mov r4,r5 */
    /* 8c04292e  mov.w @(0x8c0429ba),r2 */
    /* 8c042930  mov r4,r6 */
    /* 8c042932  mov.w @(0x8c0429b8),r3 */
    /* 8c042934  mov r4,r8 */
    /* 8c042936  mov.w @(0x8c0429bc),r1 */
    r1 = 0xa8u;
    /* 8c042938  add r2,r5 */
    r5 = r4 + 0xd8u;
    /* 8c04293a  add r3,r6 */
    r6 = r4 + 0x108u;
    /* 8c04293c  add #20,r8 */
    r8 = r4 + 20u;
    /* 8c04293e  bsr 0x8c04273c; 8c042940  add r1,r4 */
    r4 += r1;
    sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(6, r6); sh4_set_r(8, r8);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = 0;
    r0 = tc_call(0x8c04273cu, &a);
    fr0 = u2f(r0);
    r7 = sh4_r(7); r8 = sh4_r(8);
    /* 8c042942  mov #84,r0 */
    /* 8c042944  fmov.s fr0,@r8 */
    wrf32(r8, fr0);
    /* 8c042946  mov.l @(r0,r15),r8 */
    r8 = rd32(r15 + 0x54u);
    /* 8c042948  mov #84,r0 */
    /* 8c04294a  mov.l @(r0,r15),r6 */
    r6 = rd32(r15 + 0x54u);
    /* 8c04294c  mov #84,r0 */
    /* 8c04294e  mov.l @(r0,r15),r5 */
    r5 = rd32(r15 + 0x54u);
    /* 8c042950  mov #84,r0 */
    /* 8c042952  mov.w @(0x8c0429bc),r2 */
    /* 8c042954  add #16,r8 */
    r8 += 16u;
    /* 8c042956  mov.w @(0x8c0429ba),r3 */
    /* 8c042958  mov.l @(r0,r15),r4 */
    r4 = rd32(r15 + 0x54u);
    /* 8c04295a  add r2,r5 */
    r5 += 0xa8u;
    /* 8c04295c  add r3,r6 */
    r6 += 0xd8u;
    /* 8c04295e  bsr 0x8c04273c; 8c042960  add #120,r4 */
    r4 += 120u;
    sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(6, r6); sh4_set_r(8, r8);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = 0;
    r0 = tc_call(0x8c04273cu, &a);
    fr0 = u2f(r0);
    r8 = sh4_r(8);
    /* 8c042962  mov #84,r0 */
    /* 8c042964  mov.w @(0x8c0429bc),r1 */
    /* 8c042966  mov.w @(0x8c0429b8),r3 */
    /* 8c042968  mov.w @(0x8c0429ba),r2 */
    /* 8c04296a  fmov.s fr0,@r8 */
    wrf32(r8, fr0);
    /* 8c04296c  mov.l @(r0,r15),r7 */
    r7 = rd32(r15 + 0x54u);
    /* 8c04296e  mov #84,r0 */
    /* 8c042970  mov.l @(r0,r15),r6 */
    r6 = rd32(r15 + 0x54u);
    /* 8c042972  mov #84,r0 */
    /* 8c042974  mov.l @(r0,r15),r5 */
    r5 = rd32(r15 + 0x54u);
    /* 8c042976  mov #84,r0 */
    /* 8c042978  mov.l @(r0,r15),r4 */
    r4 = rd32(r15 + 0x54u);
    /* 8c04297a  add r3,r7 */
    r7 += 0x108u;
    /* 8c04297c  add r1,r5 */
    r5 += 0xa8u;
    /* 8c04297e  add r2,r6 */
    r6 += 0xd8u;
    /* 8c042980  bsr 0x8c042524; 8c042982  add #24,r4 */
    r4 += 24u;
    sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(6, r6); sh4_set_r(7, r7);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = 0;
    r0 = tc_call(0x8c042524u, &a);
    r6 = sh4_r(6); r7 = sh4_r(7);
    /* 8c042984  mov #84,r0 */
    /* 8c042986  mov.w @(0x8c0429bc),r3 */
    /* 8c042988  mov.l @(r0,r15),r5 */
    r5 = rd32(r15 + 0x54u);
    /* 8c04298a  mov #84,r0 */
    /* 8c04298c  mov.l @(r0,r15),r4 */
    r4 = rd32(r15 + 0x54u);
    /* 8c04298e  add r3,r5 */
    r5 += 0xa8u;
    /* 8c042990  bsr 0x8c042392; 8c042992  add #120,r4 */
    r4 += 120u;
    sh4_set_r(4, r4); sh4_set_r(5, r5);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = 0;
    r0 = tc_call(0x8c042392u, &a);
    r4 = sh4_r(4); r6 = sh4_r(6); r7 = sh4_r(7);
    /* 8c042994  tst r0,r0 */
    /* 8c042996  bf 0x8c0429be */
    if (r0 == 0) {
        /* 8c042998  mov #84,r0 */
        /* 8c04299a  mov.w @(0x8c0429bc),r2 */
        /* 8c04299c  mov.l @(r0,r15),r7 */
        r7 = rd32(r15 + 0x54u);
        /* 8c04299e  mov #84,r0 */
        /* 8c0429a0  mov.l @(r0,r15),r6 */
        r6 = rd32(r15 + 0x54u);
        /* 8c0429a2  mov #84,r0 */
        /* 8c0429a4  mov.l @(r0,r15),r5 */
        r5 = rd32(r15 + 0x54u);
        /* 8c0429a6  mov r15,r4 */
        r4 = r15;
        /* 8c0429a8  mov.w @(0x8c0429ba),r3 */
        /* 8c0429aa  add r2,r6 */
        r6 += 0xa8u;
        /* 8c0429ac  add #120,r5 */
        r5 += 120u;
        /* 8c0429ae  add r3,r7 */
        r7 += 0xd8u;
        /* 8c0429b0  bsr 0x8c042524; 8c0429b2  add #36,r4 */
        r4 += 36u;
        sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(6, r6); sh4_set_r(7, r7);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = 0;
        r0 = tc_call(0x8c042524u, &a);
        r7 = sh4_r(7);
        /* 8c0429b4  bra 0x8c0429e0; 8c0429b6  nop */
    } else {
        /* 8c0429be  mov #84,r0 */
        /* 8c0429c0  mov.w @(0x8c042afa),r3 */
        /* 8c0429c2  mov.l @(r0,r15),r5 */
        /* 8c0429c4  mov.l @(0x8c042b04),r2 */
        /* 8c0429c6  add r3,r5 */
        r5 = rd32(r15 + 0x54u) + 0x84u;
        /* 8c0429c8  jsr @r2; 8c0429ca  mov r15,r4 */
        r4 = r15;
        sh4_set_r(4, r4); sh4_set_r(5, r5);
        a.r[0] = r15;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = 0;
        r0 = tc_call(0x8c062e1eu, &a);
        r7 = sh4_r(7);
        /* 8c0429cc  mov r15,r3 */
        /* 8c0429ce  add #24,r3 */
        r3 = r15 + 24u;
        /* 8c0429d0  mov.l @r3,r1 */
        r1 = rd32(r3);
        /* 8c0429d2  mov r15,r2 */
        /* 8c0429d4  add #36,r2 */
        r2 = r15 + 36u;
        /* 8c0429d6  mov.l @(4,r3),r0 */
        r0 = rd32(r3 + 4u);
        /* 8c0429d8  mov.l r1,@r2 */
        wr32(r2, r1);
        /* 8c0429da  mov.l r0,@(4,r2) */
        wr32(r2 + 4u, r0);
        /* 8c0429dc  mov.l @(8,r3),r1 */
        /* 8c0429de  mov.l r1,@(8,r2) */
        wr32(r2 + 8u, rd32(r3 + 8u));
    }
    /* 8c0429e0  mov #84,r0 */
    /* 8c0429e2  mov.w @(0x8c042afe),r2 */
    /* 8c0429e4  mov.l @(r0,r15),r6 */
    r6 = rd32(r15 + 0x54u);
    /* 8c0429e6  mov #84,r0 */
    /* 8c0429e8  mov.l @(r0,r15),r5 */
    r5 = rd32(r15 + 0x54u);
    /* 8c0429ea  mov r15,r4 */
    r4 = r15;
    /* 8c0429ec  mov.w @(0x8c042afc),r3 */
    /* 8c0429ee  add r2,r5 */
    r5 += 0xd8u;
    /* 8c0429f0  add r3,r6 */
    r6 += 0xa8u;
    /* 8c0429f2  bsr 0x8c042324; 8c0429f4  add #72,r4 */
    r4 += 72u;
    sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(6, r6);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = 0;
    r0 = tc_call(0x8c042324u, &a);
    r6 = sh4_r(6); r7 = sh4_r(7);
    /* 8c0429f6  mov #84,r0 */
    /* 8c0429f8  mov.w @(0x8c042afc),r1 */
    /* 8c0429fa  mov.l @(r0,r15),r3 */
    r3 = rd32(r15 + 0x54u);
    /* 8c0429fc  mov r15,r5 */
    /* 8c0429fe  mov r15,r4 */
    r4 = r15;
    /* 8c042a00  add #72,r5 */
    r5 = r15 + 72u;
    /* 8c042a02  mov r3,r2 */
    /* 8c042a04  add r1,r2 */
    r2 = r3 + 0xa8u;
    /* 8c042a06  mov.l @r2,r1 */
    r1 = rd32(r2);
    /* 8c042a08  mov.l @(4,r2),r0 */
    r0 = rd32(r2 + 4u);
    /* 8c042a0a  mov.l r1,@(36,r3) */
    wr32(r3 + 36u, r1);
    /* 8c042a0c  mov.l r0,@(40,r3) */
    wr32(r3 + 40u, r0);
    /* 8c042a0e  mov #84,r0 */
    /* 8c042a10  mov.l @(8,r2),r1 */
    /* 8c042a12  mov.l r1,@(44,r3) */
    wr32(r3 + 44u, rd32(r2 + 8u));
    /* 8c042a14  mov r15,r3 */
    /* 8c042a16  add #36,r3 */
    r3 = r15 + 36u;
    /* 8c042a18  mov.l @(r0,r15),r0 */
    r0 = rd32(r15 + 0x54u);
    /* 8c042a1a  mov.l @r3,r2 */
    r2 = rd32(r3);
    /* 8c042a1c  mov.l @(4,r3),r1 */
    r1 = rd32(r3 + 4u);
    /* 8c042a1e  mov.l r2,@(48,r0) */
    wr32(r0 + 48u, r2);
    /* 8c042a20  mov.l r1,@(52,r0) */
    wr32(r0 + 52u, r1);
    /* 8c042a22  mov.l @(8,r3),r2 */
    /* 8c042a24  mov.l r2,@(56,r0) */
    wr32(r0 + 56u, rd32(r3 + 8u));
    /* 8c042a26  mova @(0x8c042b08),r0 */
    /* 8c042a28  fmov.s @r0,fr4 */
    fr4 = rdf32(0x8c042b08u);
    /* 8c042a2a  bsr 0x8c0422ea; 8c042a2c  add #60,r4 */
    r4 += 60u;
    sh4_set_r(4, r4); sh4_set_r(5, r5);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr4;
    r0 = tc_call(0x8c0422eau, &a);
    r6 = sh4_r(6); r7 = sh4_r(7);
    /* 8c042a2e  fldi1 fr4 */
    fr4 = 1.0f;
    /* 8c042a30  fadd fr4,fr4 */
    fr4 = fr4 + fr4;
    /* 8c042a32  mov r15,r5 */
    /* 8c042a34  mov r15,r4 */
    r4 = r15;
    /* 8c042a36  add #36,r5 */
    r5 = r15 + 36u;
    /* 8c042a38  bsr 0x8c0422ea; 8c042a3a  add #48,r4 */
    r4 += 48u;
    sh4_set_r(4, r4); sh4_set_r(5, r5);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr4;
    r0 = tc_call(0x8c0422eau, &a);
    r7 = sh4_r(7);
    /* 8c042a3c  mov #84,r0 */
    /* 8c042a3e  mov r15,r5 */
    /* 8c042a40  mov.l @(r0,r15),r6 */
    r6 = rd32(r15 + 0x54u);
    /* 8c042a42  mov #84,r0 */
    /* 8c042a44  mov.l @(r0,r15),r4 */
    r4 = rd32(r15 + 0x54u);
    /* 8c042a46  add #60,r5 */
    r5 = r15 + 60u;
    /* 8c042a48  add #24,r6 */
    r6 += 24u;
    /* 8c042a4a  bsr 0x8c042324; 8c042a4c  add #60,r4 */
    r4 += 60u;
    sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(6, r6);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = 0;
    r0 = tc_call(0x8c042324u, &a);
    r6 = sh4_r(6); r7 = sh4_r(7);
    /* 8c042a4e  mov #84,r0 */
    /* 8c042a50  mov r15,r5 */
    /* 8c042a52  mov.l @(r0,r15),r4 */
    r4 = rd32(r15 + 0x54u);
    /* 8c042a54  add #48,r5 */
    r5 = r15 + 48u;
    /* 8c042a56  bsr 0x8c042344; 8c042a58  add #60,r4 */
    r4 += 60u;
    sh4_set_r(4, r4); sh4_set_r(5, r5);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = 0;
    r0 = tc_call(0x8c042344u, &a);
    r6 = sh4_r(6); r7 = sh4_r(7);
    /* 8c042a5a  fldi1 fr4 */
    fr4 = 1.0f;
    /* 8c042a5c  fadd fr4,fr4 */
    fr4 = fr4 + fr4;
    /* 8c042a5e  mov r15,r5 */
    /* 8c042a60  mov r15,r4 */
    r4 = r15;
    /* 8c042a62  add #72,r5 */
    r5 = r15 + 72u;
    /* 8c042a64  bsr 0x8c0422ea; 8c042a66  add #60,r4 */
    r4 += 60u;
    sh4_set_r(4, r4); sh4_set_r(5, r5);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr4;
    r0 = tc_call(0x8c0422eau, &a);
    r7 = sh4_r(7);
    /* 8c042a68  mov #84,r0 */
    /* 8c042a6a  mov r15,r6 */
    /* 8c042a6c  mov.l @(r0,r15),r5 */
    r5 = rd32(r15 + 0x54u);
    /* 8c042a6e  mov #84,r0 */
    /* 8c042a70  mov.l @(r0,r15),r4 */
    r4 = rd32(r15 + 0x54u);
    /* 8c042a72  add #36,r6 */
    r6 = r15 + 36u;
    /* 8c042a74  add #24,r5 */
    r5 += 24u;
    /* 8c042a76  bsr 0x8c042304; 8c042a78  add #72,r4 */
    r4 += 72u;
    sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(6, r6);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = 0;
    r0 = tc_call(0x8c042304u, &a);
    r6 = sh4_r(6); r7 = sh4_r(7);
    /* 8c042a7a  mov #84,r0 */
    /* 8c042a7c  mov r15,r5 */
    /* 8c042a7e  mov.l @(r0,r15),r4 */
    r4 = rd32(r15 + 0x54u);
    /* 8c042a80  add #60,r5 */
    r5 = r15 + 60u;
    /* 8c042a82  bsr 0x8c042344; 8c042a84  add #72,r4 */
    r4 += 72u;
    sh4_set_r(4, r4); sh4_set_r(5, r5);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = 0;
    r0 = tc_call(0x8c042344u, &a);
    r4 = sh4_r(4); r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7);
    /* 8c042a86  mov #84,r0 */
    r0 = 0x54u;
    /* 8c042a88  bsr 0x8c04281e; 8c042a8a  mov.l @(r0,r15),r4 */
    r4 = rd32(r0 + r15);
    sh4_set_r(4, r4);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = 0;
    r0 = tc_call(0x8c04281eu, &a);
    /* 8c042a8c  add #88,r15 */
    r15 += 88u;
    /* 8c042a8e  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c042a90  rts; 8c042a92  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8);
    return;
}
