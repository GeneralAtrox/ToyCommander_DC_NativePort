#include "tc_rt.h"

void fn_8c03561c(s32 param_2)
{
    u32 r0 = 0, r3 = 0, r4 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, pr = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_2;
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r3; (void)r4; (void)r11; (void)r12; (void)r13; (void)r15; (void)pr; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4;
    /* 8c03561c  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c03561e  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c035620  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c035622  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c035624  add #-16,r15 */
    r15 -= 16u;
    /* 8c035626  mova @(0x8c03567c),r0 */
    /* 8c035628  mov r4,r12 */
    r12 = r4;
    /* 8c03562a  fmov.s @r0,fr3 */
    /* 8c03562c  mov.w @(0x8c035674),r0 */
    /* 8c03562e  fmov.s @(r0,r12),fr2 */
    /* 8c035630  fmul fr3,fr2 */
    fr2 = rdf32(r4 + 0xd8u) * rdf32(0x8c03567cu);
    /* 8c035632  fmov.s fr2,@r15 */
    wrf32(r15, fr2);
    /* 8c035634  mov.l @(52,r12),r4 */
    r4 = rd32(r4 + 52u);
    /* 8c035636  mov.l @(4,r4),r3 */
    r3 = rd32(r4 + 4u);
    /* 8c035638  add r3,r4 */
    r4 += r3;
    /* 8c03563a  mov.b @r4,r0 */
    /* 8c03563c  extu.b r0,r0 */
    r0 = (u32)(s32)(s8)rd8(r4) & 0xffu;
    /* 8c03563e  cmp/eq #0,r0 */
    /* 8c035640  bt 0x8c03564a */
    if (r0 == 0x0u) {
        /* 8c03564a  mov #64,r0 */
        /* 8c03564c  add #4,r4 */
        r4 += 4u;
        /* 8c03564e  fmov.s @(r0,r4),fr4 */
        fr4 = rdf32(r4 + 0x40u);
        /* 8c035650  mov #8,r0 */
        r0 = 0x8u;
        /* 8c035652  fmov fr4,fr2 */
        /* 8c035654  fmul fr4,fr2 */
        fr2 = fr4 * fr4;
        /* 8c035656  fmov.s fr2,@(r0,r15) */
        wrf32(r0 + r15, fr2);
        /* 8c035658  mov #68,r0 */
        /* 8c03565a  fmov.s @(r0,r4),fr4 */
        fr4 = rdf32(r4 + 0x44u);
        /* 8c03565c  mov #4,r0 */
        r0 = 0x4u;
        /* 8c03565e  fmov fr4,fr2 */
        /* 8c035660  fmul fr4,fr2 */
        fr2 = fr4 * fr4;
        /* 8c035662  fmov.s fr2,@(r0,r15) */
        wrf32(r0 + r15, fr2);
        /* 8c035664  mov #72,r0 */
        /* 8c035666  fmov.s @(r0,r4),fr4 */
        fr4 = rdf32(r4 + 0x48u);
        /* 8c035668  mov #12,r0 */
        r0 = 0xcu;
        /* 8c03566a  fmov fr4,fr2 */
        /* 8c03566c  fmul fr4,fr2 */
        fr2 = fr4 * fr4;
        /* 8c03566e  bra 0x8c035696; 8c035670  fmov.s fr2,@(r0,r15) */
        wrf32(r0 + r15, fr2);
    } else {
        /* 8c035642  cmp/eq #1,r0 */
        /* 8c035644  bt 0x8c035680 */
        if (r0 == 0x1u) {
            /* 8c035680  mov #12,r0 */
            /* 8c035682  add #4,r4 */
            r4 += 4u;
            /* 8c035684  fmov.s @(r0,r4),fr4 */
            fr4 = rdf32(r4 + 0xcu);
            /* 8c035686  mov #12,r0 */
            r0 = 0xcu;
            /* 8c035688  fmov fr4,fr2 */
            /* 8c03568a  fmul fr4,fr2 */
            fr2 = fr4 * fr4;
            /* 8c03568c  fmov.s fr2,@(r0,r15) */
            wrf32(r0 + r15, fr2);
            /* 8c03568e  mov #4,r0 */
            r0 = 0x4u;
            /* 8c035690  fmov.s fr2,@(r0,r15) */
            wrf32(r0 + r15, fr2);
            /* 8c035692  mov #8,r0 */
            r0 = 0x8u;
            /* 8c035694  fmov.s fr2,@(r0,r15) */
            wrf32(r0 + r15, fr2);
        } else {
            /* 8c035646  bra 0x8c035696; 8c035648  nop */
        }
    }
    /* 8c035696  mov.l @(0x8c035784),r2 */
    /* 8c035698  mov r12,r4 */
    r4 = r12;
    /* 8c03569a  fldi0 fr4 */
    fr4 = 0.0f;
    /* 8c03569c  jsr @r2; 8c03569e  add #84,r4 */
    r4 += 84u;
    sh4_set_r(12, r12);
    a.r[0] = r4;
    a.r[1] = 0;
    a.fr[0] = fr4;
    r0 = tc_call(0x8c0622f6u, &a);
    r12 = sh4_r(12);
    /* 8c0356a0  mova @(0x8c035788),r0 */
    /* 8c0356a2  fmov.s @r15,fr1 */
    fr1 = rdf32(r15);
    /* 8c0356a4  fmov.s @r0,fr4 */
    fr4 = rdf32(0x8c035788u);
    /* 8c0356a6  mov #12,r0 */
    /* 8c0356a8  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0xcu);
    /* 8c0356aa  mov #4,r0 */
    /* 8c0356ac  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x4u);
    /* 8c0356ae  mov #12,r0 */
    /* 8c0356b0  fmov fr4,fr0 */
    fr0 = fr4;
    /* 8c0356b2  mov r12,r13 */
    /* 8c0356b4  fadd fr3,fr2 */
    fr2 = fr2 + fr3;
    /* 8c0356b6  add #84,r13 */
    r13 = r12 + 84u;
    /* 8c0356b8  fmul fr1,fr2 */
    /* 8c0356ba  fdiv fr2,fr0 */
    fr0 = fr0 / (fr2 * fr1);
    /* 8c0356bc  fmov.s fr0,@r13 */
    wrf32(r13, fr0);
    /* 8c0356be  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0xcu);
    /* 8c0356c0  mov #8,r0 */
    /* 8c0356c2  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x8u);
    /* 8c0356c4  mov #16,r0 */
    r0 = 0x10u;
    /* 8c0356c6  fmov.s @r15,fr1 */
    /* 8c0356c8  fadd fr3,fr2 */
    /* 8c0356ca  fmov fr4,fr0 */
    /* 8c0356cc  fmul fr1,fr2 */
    /* 8c0356ce  fdiv fr2,fr0 */
    fr0 = fr4 / ((fr2 + fr3) * rdf32(r15));
    /* 8c0356d0  fmov.s fr0,@(r0,r13) */
    wrf32(r0 + r13, fr0);
    /* 8c0356d2  mov #4,r0 */
    /* 8c0356d4  fmov.s @(r0,r15),fr3 */
    /* 8c0356d6  mov #8,r0 */
    /* 8c0356d8  fmov.s @(r0,r15),fr2 */
    /* 8c0356da  fmov.s @r15,fr1 */
    /* 8c0356dc  fadd fr3,fr2 */
    /* 8c0356de  fmul fr1,fr2 */
    /* 8c0356e0  fdiv fr2,fr4 */
    fr4 = fr4 / ((rdf32(r15 + 0x8u) + rdf32(r15 + 0x4u)) * rdf32(r15));
    /* 8c0356e2  mov #32,r0 */
    r0 = 0x20u;
    /* 8c0356e4  mov.l @(0x8c03578c),r11 */
    r11 = 0x8c06263au;
    /* 8c0356e6  fmov.s fr4,@(r0,r13) */
    wrf32(r0 + r13, fr4);
    /* 8c0356e8  mova @(0x8c035790),r0 */
    /* 8c0356ea  fmov.s @r0,fr3 */
    fr3 = rdf32(0x8c035790u);
    /* 8c0356ec  fmov.s @r13,fr2 */
    /* 8c0356ee  fcmp/gt fr3,fr2 */
    /* 8c0356f0  bf 0x8c0356fe */
    if (rdf32(r13) > fr3) {
        /* 8c0356f2  fmov.s @r13,fr2 */
        /* 8c0356f4  mov r13,r5 */
        /* 8c0356f6  fmov fr3,fr4 */
        /* 8c0356f8  fdiv fr2,fr4 */
        fr4 = fr3 / rdf32(r13);
        /* 8c0356fa  jsr @r11; 8c0356fc  mov r13,r4 */
        r4 = r13;
        sh4_set_r(11, r11); sh4_set_r(13, r13);
        a.r[0] = r13;
        a.r[1] = r13;
        a.fr[0] = fr4;
        r0 = tc_call(0x8c06263au, &a);
        r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
    }
    /* 8c0356fe  mova @(0x8c035790),r0 */
    /* 8c035700  fmov.s @r0,fr3 */
    fr3 = rdf32(0x8c035790u);
    /* 8c035702  mov #16,r0 */
    r0 = 0x10u;
    /* 8c035704  fmov.s @(r0,r13),fr2 */
    /* 8c035706  fcmp/gt fr3,fr2 */
    /* 8c035708  bf 0x8c035716 */
    if (rdf32(r13 + 0x10u) > fr3) {
        /* 8c03570a  fmov.s @(r0,r13),fr2 */
        /* 8c03570c  mov r13,r5 */
        /* 8c03570e  fmov fr3,fr4 */
        /* 8c035710  fdiv fr2,fr4 */
        fr4 = fr3 / rdf32(r0 + r13);
        /* 8c035712  jsr @r11; 8c035714  mov r13,r4 */
        r4 = r13;
        sh4_set_r(11, r11); sh4_set_r(13, r13);
        a.r[0] = r13;
        a.r[1] = r13;
        a.fr[0] = fr4;
        r0 = tc_call(0x8c06263au, &a);
        r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
    }
    /* 8c035716  mova @(0x8c035790),r0 */
    /* 8c035718  fmov.s @r0,fr3 */
    fr3 = rdf32(0x8c035790u);
    /* 8c03571a  mov #32,r0 */
    r0 = 0x20u;
    /* 8c03571c  fmov.s @(r0,r13),fr2 */
    /* 8c03571e  fcmp/gt fr3,fr2 */
    /* 8c035720  bf 0x8c03572e */
    if (rdf32(r13 + 0x20u) > fr3) {
        /* 8c035722  fmov.s @(r0,r13),fr2 */
        /* 8c035724  mov r13,r5 */
        /* 8c035726  fmov fr3,fr4 */
        /* 8c035728  fdiv fr2,fr4 */
        fr4 = fr3 / rdf32(r0 + r13);
        /* 8c03572a  jsr @r11; 8c03572c  mov r13,r4 */
        r4 = r13;
        sh4_set_r(11, r11); sh4_set_r(13, r13);
        a.r[0] = r13;
        a.r[1] = r13;
        a.fr[0] = fr4;
        r0 = tc_call(0x8c06263au, &a);
        r12 = sh4_r(12); r13 = sh4_r(13);
    }
    /* 8c03572e  mov.w @(0x8c03577a),r0 */
    /* 8c035730  mov #0,r3 */
    /* 8c035732  mov.l r3,@(r0,r12) */
    wr32(r12 + 0x10cu, 0x0u);
    /* 8c035734  add #16,r15 */
    r15 += 16u;
    /* 8c035736  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c035738  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c03573a  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c03573c  rts; 8c03573e  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
