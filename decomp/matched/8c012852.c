#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

void fn_8c012852(s32 param_r4, s32 param_r5, u32 param_r6, u32 param_r7, s32 param_7, s32 param_8, f32 param_fr4)
{
    u32 r0 = 0, r2 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0, fpul = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    (void)param_7;
    (void)param_8;
    r4 = (u32)param_r4;
    r5 = (u32)param_r5;
    r6 = (u32)param_r6;
    r7 = (u32)param_r7;
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r4; (void)r5; (void)r6; (void)r7; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fpul; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10;
    /* 8c012852  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c012854  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c012856  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c012858  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c01285a  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c01285c  add #-80,r15 */
    r15 -= 80u;
    /* 8c01285e  mov #12,r0 */
    r0 = 0xcu;
    /* 8c012860  mov r5,r10 */
    r10 = r5;
    /* 8c012862  mov.l @(0x8c01298c),r11 */
    r11 = 0x8c0612e4u;
    /* 8c012864  mov r4,r12 */
    r12 = r4;
    /* 8c012866  mov.l r7,@(8,r15) */
    wr32(r15 + 8u, r7);
    /* 8c012868  fmov.s fr4,@(r0,r15) */
    wrf32(r0 + r15, fr4);
    /* 8c01286a  mov.w @(0x8c012986),r0 */
    /* 8c01286c  mov.l @(r0,r10),r3 */
    /* 8c01286e  tst r3,r3 */
    t = rd32(r5 + 0x250u) == 0;
    /* 8c012870  bf/s 0x8c012878; 8c012872  mov r6,r13 */
    r13 = r6;
    if (!t) {
        /* 8c012878  mov r12,r4 */
        /* 8c01287a  add #36,r4 */
        r4 = r12 + 36u;
        /* 8c01287c  mov r13,r6 */
        /* 8c01287e  fmov.s @r4+,fr9 */
        fr9 = rdf32(r4);
        r4 += 4u;
        /* 8c012880  fmov.s @r6+,fr6 */
        fr6 = rdf32(r13);
        r6 = r13 + 4u;
        /* 8c012882  mov r15,r7 */
        /* 8c012884  fmov.s @r4+,fr8 */
        fr8 = rdf32(r4);
        r4 += 4u;
        /* 8c012886  add #68,r7 */
        r7 = r15 + 68u;
        /* 8c012888  fmov.s @r6+,fr7 */
        fr7 = rdf32(r6);
        r6 += 4u;
        /* 8c01288a  fsub fr6,fr9 */
        fr9 = fr9 - fr6;
        /* 8c01288c  fmov.s @r4,fr5 */
        fr5 = rdf32(r4);
        /* 8c01288e  mov r7,r5 */
        /* 8c012890  fmov.s @r6,fr4 */
        fr4 = rdf32(r6);
        /* 8c012892  fsub fr7,fr8 */
        fr8 = fr8 - fr7;
        /* 8c012894  add #8,r5 */
        r5 = r7 + 8u;
        /* 8c012896  mov r15,r4 */
        r4 = r15;
        /* 8c012898  fsub fr4,fr5 */
        fr5 = fr5 - fr4;
        /* 8c01289a  fmov.s fr5,@r5 */
        wrf32(r5, fr5);
        /* 8c01289c  fmov.s fr8,@-r5 */
        r5 -= 4u;
        wrf32(r5, fr8);
        /* 8c01289e  fmov.s fr9,@r7 */
        wrf32(r7, fr9);
        /* 8c0128a0  jsr @r11; 8c0128a2  add #68,r4 */
        r4 += 68u;
        sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        r0 = tc_call(r11, &a);
        fr0 = u2f(r0);
        r10 = sh4_r(10); r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c0128a4  fsqrt fr0 */
        fr0 = sh4_fsqrt_rm(fr0);
        /* 8c0128a6  mov.w @(0x8c012988),r0 */
        /* 8c0128a8  fmov fr0,fr4 */
        fr4 = fr0;
        /* 8c0128aa  fmov fr4,fr2 */
        fr2 = fr4;
        /* 8c0128ac  fmov.s fr4,@r15 */
        wrf32(r15, fr4);
        /* 8c0128ae  fmov.s @(r0,r10),fr3 */
        /* 8c0128b0  fcmp/gt fr2,fr3 */
        /* 8c0128b2  bf 0x8c0128f4 */
        if (rdf32(r10 + 0x254u) > fr2) {
            /* 8c0128b4  mova @(0x8c012990),r0 */
            /* 8c0128b6  mov r13,r4 */
            /* 8c0128b8  fmov.s @r0,fr0 */
            fr0 = rdf32(0x8c012990u);
            /* 8c0128ba  mov r12,r7 */
            /* 8c0128bc  mov.w @(0x8c012988),r0 */
            /* 8c0128be  add #36,r7 */
            r7 = r12 + 36u;
            /* 8c0128c0  mov r7,r5 */
            /* 8c0128c2  add #8,r5 */
            r5 = r7 + 8u;
            /* 8c0128c4  fmov.s @(r0,r10),fr3 */
            /* 8c0128c6  mova @(0x8c012994),r0 */
            /* 8c0128c8  fmul fr0,fr3 */
            /* 8c0128ca  fmov.s @r0,fr0 */
            /* 8c0128cc  mov #100,r0 */
            /* 8c0128ce  fmac fr0,fr2,fr3 */
            fr3 = sh4_fmac(rdf32(0x8c012994u), fr2, (rdf32(r10 + 0x254u) * fr0));
            /* 8c0128d0  fmov fr3,fr10 */
            /* 8c0128d2  fneg fr10 */
            /* 8c0128d4  fmov fr10,fr0 */
            fr0 = (-fr3);
            /* 8c0128d6  fmov.s fr3,@r15 */
            wrf32(r15, fr3);
            /* 8c0128d8  mov.l @(r0,r15),r6 */
            r6 = rd32(r15 + 0x64u);
            /* 8c0128da  fmov.s @r4+,fr8 */
            fr8 = rdf32(r13);
            r4 = r13 + 4u;
            /* 8c0128dc  add #12,r6 */
            r6 += 12u;
            /* 8c0128de  fmov.s @r6+,fr6 */
            fr6 = rdf32(r6);
            r6 += 4u;
            /* 8c0128e0  fmov.s @r4+,fr9 */
            fr9 = rdf32(r4);
            r4 += 4u;
            /* 8c0128e2  fmov.s @r6+,fr7 */
            fr7 = rdf32(r6);
            r6 += 4u;
            /* 8c0128e4  fmac fr0,fr6,fr8 */
            fr8 = sh4_fmac(fr0, fr6, fr8);
            /* 8c0128e6  fmov.s @r4,fr5 */
            fr5 = rdf32(r4);
            /* 8c0128e8  fmov.s @r6,fr4 */
            fr4 = rdf32(r6);
            /* 8c0128ea  fmac fr0,fr7,fr9 */
            fr9 = sh4_fmac(fr0, fr7, fr9);
            /* 8c0128ec  fmac fr0,fr4,fr5 */
            fr5 = sh4_fmac(fr0, fr4, fr5);
            /* 8c0128ee  fmov.s fr5,@r5 */
            wrf32(r5, fr5);
            /* 8c0128f0  fmov.s fr9,@-r5 */
            r5 -= 4u;
            wrf32(r5, fr9);
            /* 8c0128f2  fmov.s fr8,@r7 */
            wrf32(r7, fr8);
        }
        /* 8c0128f4  mov r12,r4 */
        /* 8c0128f6  mov r13,r6 */
        /* 8c0128f8  add #36,r4 */
        r4 = r12 + 36u;
        /* 8c0128fa  mov r15,r7 */
        /* 8c0128fc  add #56,r7 */
        r7 = r15 + 56u;
        /* 8c0128fe  mov.w @(0x8c012988),r0 */
        r0 = 0x254u;
        /* 8c012900  mov r7,r5 */
        /* 8c012902  fmov.s @r15,fr3 */
        fr3 = rdf32(r15);
        /* 8c012904  add #8,r5 */
        r5 = r7 + 8u;
        /* 8c012906  mov.l @(0x8c012998),r3 */
        /* 8c012908  fmov.s fr3,@(r0,r10) */
        wrf32(r0 + r10, fr3);
        /* 8c01290a  mov #100,r0 */
        /* 8c01290c  fmov.s @r6+,fr7 */
        fr7 = rdf32(r13);
        r6 = r13 + 4u;
        /* 8c01290e  fmov.s @r4+,fr8 */
        fr8 = rdf32(r4);
        r4 += 4u;
        /* 8c012910  fmov.s @r6+,fr6 */
        fr6 = rdf32(r6);
        r6 += 4u;
        /* 8c012912  fmov.s @r4+,fr9 */
        fr9 = rdf32(r4);
        r4 += 4u;
        /* 8c012914  fsub fr7,fr8 */
        fr8 = fr8 - fr7;
        /* 8c012916  fmov.s @r6,fr4 */
        fr4 = rdf32(r6);
        /* 8c012918  fmov.s @r4,fr5 */
        fr5 = rdf32(r4);
        /* 8c01291a  fsub fr6,fr9 */
        fr9 = fr9 - fr6;
        /* 8c01291c  mov r15,r4 */
        r4 = r15;
        /* 8c01291e  fsub fr4,fr5 */
        fr5 = fr5 - fr4;
        /* 8c012920  fmov.s fr5,@r5 */
        wrf32(r5, fr5);
        /* 8c012922  fmov.s fr9,@-r5 */
        r5 -= 4u;
        wrf32(r5, fr9);
        /* 8c012924  fmov.s fr8,@r7 */
        wrf32(r7, fr8);
        /* 8c012926  mov.l @(r0,r15),r5 */
        /* 8c012928  add #12,r5 */
        r5 = rd32(r15 + 0x64u) + 12u;
        /* 8c01292a  jsr @r3; 8c01292c  add #56,r4 */
        r4 += 56u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = 0;
        r0 = tc_call(0x8c0612ccu, &a);
        fr0 = u2f(r0);
        r12 = sh4_r(12);
        /* 8c01292e  mov #12,r0 */
        /* 8c012930  mov.l @(0x8c01299c),r3 */
        /* 8c012932  fmov.s @(r0,r15),fr3 */
        fr3 = rdf32(r15 + 0xcu);
        /* 8c012934  mov #16,r0 */
        r0 = 0x10u;
        /* 8c012936  mov r15,r4 */
        r4 = r15;
        /* 8c012938  mov r12,r5 */
        /* 8c01293a  fdiv fr3,fr0 */
        fr0 = fr0 / fr3;
        /* 8c01293c  fmov.s fr0,@(r0,r15) */
        wrf32(r0 + r15, fr0);
        /* 8c01293e  jsr @r3; 8c012940  add #20,r4 */
        r4 += 20u;
        a.r[0] = r4;
        a.r[1] = r12;
        a.r[2] = 0;
        r0 = tc_call(0x8c062e1eu, &a);
        /* 8c012942  mov #108,r0 */
        /* 8c012944  mov.l @(0x8c0129a0),r3 */
        /* 8c012946  mov.l @(r0,r15),r2 */
        r2 = rd32(r15 + 0x6cu);
        /* 8c012948  mov #16,r0 */
        /* 8c01294a  fmov.s @(r0,r15),fr2 */
        fr2 = rdf32(r15 + 0x10u);
        /* 8c01294c  mov r15,r5 */
        /* 8c01294e  lds r2,fpul */
        fpul = r2;
        /* 8c012950  mov r15,r4 */
        r4 = r15;
        /* 8c012952  add #20,r5 */
        r5 = r15 + 20u;
        /* 8c012954  float fpul,fr3 */
        /* 8c012956  fmul fr2,fr3 */
        /* 8c012958  fneg fr3 */
        /* 8c01295a  ftrc fr3,fpul */
        fpul = (u32)sh4_ftrc((-(((f32)(s32)fpul) * fr2)));
        /* 8c01295c  sts fpul,r6 */
        r6 = fpul;
        /* 8c01295e  jsr @r3; 8c012960  add #20,r4 */
        r4 += 20u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        r0 = tc_call(0x8c0630aeu, &a);
        r12 = sh4_r(12);
        /* 8c012962  mov.l @(0x8c0129a4),r2 */
        /* 8c012964  mov r15,r5 */
        /* 8c012966  mov r12,r6 */
        /* 8c012968  add #20,r5 */
        r5 = r15 + 20u;
        /* 8c01296a  jsr @r2; 8c01296c  mov r12,r4 */
        r4 = r12;
        a.r[0] = r12;
        a.r[1] = r5;
        a.r[2] = r12;
        r0 = tc_call(0x8c06161cu, &a);
        r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c01296e  mova @(0x8c0129a8),r0 */
        /* 8c012970  fmov.s @r15,fr2 */
        /* 8c012972  fmov.s @r0,fr3 */
        /* 8c012974  fcmp/gt fr2,fr3 */
        /* 8c012976  bf 0x8c0129c8 */
        if (rdf32(0x8c0129a8u) > rdf32(r15)) {
            /* 8c012978  mov.w @(0x8c012986),r0 */
            /* 8c01297a  mov #0,r2 */
            /* 8c01297c  fldi0 fr2 */
            fr2 = 0.0f;
            /* 8c01297e  mov.l r2,@(r0,r10) */
            wr32(r10 + 0x250u, 0x0u);
            /* 8c012980  add #4,r0 */
            r0 = 0x254u;
            /* 8c012982  bra 0x8c0129c8; 8c012984  fmov.s fr2,@(r0,r10) */
            wrf32(r0 + r10, fr2);
        }
    } else {
        /* 8c012874  bra 0x8c0129ac; 8c012876  nop */
        /* 8c0129ac  mova @(0x8c012afc),r0 */
        /* 8c0129ae  fmov.s @r0,fr3 */
        fr3 = rdf32(0x8c012afcu);
        /* 8c0129b0  mov.w @(0x8c012aea),r0 */
        r0 = 0x254u;
        /* 8c0129b2  fmov.s @(r0,r10),fr2 */
        /* 8c0129b4  fmul fr3,fr2 */
        fr2 = rdf32(r10 + 0x254u) * fr3;
        /* 8c0129b6  fmov.s fr2,@(r0,r10) */
        wrf32(r0 + r10, fr2);
        /* 8c0129b8  mova @(0x8c012b00),r0 */
        /* 8c0129ba  fmov.s @r0,fr2 */
        fr2 = rdf32(0x8c012b00u);
        /* 8c0129bc  mov.w @(0x8c012aea),r0 */
        r0 = 0x254u;
        /* 8c0129be  fmov.s @(r0,r10),fr1 */
        /* 8c0129c0  fcmp/gt fr1,fr2 */
        /* 8c0129c2  bf 0x8c0129c8 */
        if (fr2 > rdf32(r10 + 0x254u)) {
            /* 8c0129c4  fldi0 fr1 */
            fr1 = 0.0f;
            /* 8c0129c6  fmov.s fr1,@(r0,r10) */
            wrf32(r0 + r10, fr1);
        }
    }
    /* 8c0129c8  mov r12,r4 */
    /* 8c0129ca  mov.l @(8,r15),r6 */
    r6 = rd32(r15 + 8u);
    /* 8c0129cc  add #36,r4 */
    r4 = r12 + 36u;
    /* 8c0129ce  mov r15,r7 */
    /* 8c0129d0  fmov.s @r6+,fr6 */
    fr6 = rdf32(r6);
    r6 += 4u;
    /* 8c0129d2  add #68,r7 */
    r7 = r15 + 68u;
    /* 8c0129d4  fmov.s @r4+,fr8 */
    fr8 = rdf32(r4);
    r4 += 4u;
    /* 8c0129d6  mov r7,r5 */
    /* 8c0129d8  fmov.s @r6+,fr7 */
    fr7 = rdf32(r6);
    r6 += 4u;
    /* 8c0129da  add #8,r5 */
    r5 = r7 + 8u;
    /* 8c0129dc  fmov.s @r4+,fr9 */
    fr9 = rdf32(r4);
    r4 += 4u;
    /* 8c0129de  fsub fr6,fr8 */
    fr8 = fr8 - fr6;
    /* 8c0129e0  fmov.s @r6,fr4 */
    fr4 = rdf32(r6);
    /* 8c0129e2  fmov.s @r4,fr5 */
    fr5 = rdf32(r4);
    /* 8c0129e4  fsub fr7,fr9 */
    fr9 = fr9 - fr7;
    /* 8c0129e6  mov r15,r4 */
    r4 = r15;
    /* 8c0129e8  fsub fr4,fr5 */
    fr5 = fr5 - fr4;
    /* 8c0129ea  fmov.s fr5,@r5 */
    wrf32(r5, fr5);
    /* 8c0129ec  fmov.s fr9,@-r5 */
    r5 -= 4u;
    wrf32(r5, fr9);
    /* 8c0129ee  fmov.s fr8,@r7 */
    wrf32(r7, fr8);
    /* 8c0129f0  jsr @r11; 8c0129f2  add #68,r4 */
    r4 += 68u;
    sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    r0 = tc_call(r11, &a);
    fr0 = u2f(r0);
    r10 = sh4_r(10); r11 = sh4_r(11);
    /* 8c0129f4  fsqrt fr0 */
    fr0 = sh4_fsqrt_rm(fr0);
    /* 8c0129f6  mov #4,r0 */
    r0 = 0x4u;
    /* 8c0129f8  fmov fr0,fr4 */
    fr4 = fr0;
    /* 8c0129fa  fmov.s fr4,@(r0,r15) */
    wrf32(r0 + r15, fr4);
    /* 8c0129fc  mova @(0x8c012b00),r0 */
    /* 8c0129fe  fmov.s @r0,fr3 */
    fr3 = rdf32(0x8c012b00u);
    /* 8c012a00  mov.w @(0x8c012aec),r0 */
    /* 8c012a02  fmov fr4,fr1 */
    fr1 = fr4;
    /* 8c012a04  fmov.s @(r0,r10),fr2 */
    /* 8c012a06  fadd fr3,fr2 */
    fr2 = rdf32(r10 + 0x24cu) + fr3;
    /* 8c012a08  fcmp/gt fr2,fr1 */
    /* 8c012a0a  bf 0x8c012a58 */
    if (fr1 > fr2) {
        /* 8c012a0c  mova @(0x8c012afc),r0 */
        /* 8c012a0e  mov r15,r4 */
        r4 = r15;
        /* 8c012a10  fmov.s @r0,fr0 */
        /* 8c012a12  mov.w @(0x8c012aec),r0 */
        /* 8c012a14  fmov.s @(r0,r10),fr2 */
        /* 8c012a16  mova @(0x8c012b04),r0 */
        /* 8c012a18  fmul fr0,fr2 */
        fr2 = rdf32(r10 + 0x24cu) * rdf32(0x8c012afcu);
        /* 8c012a1a  fmov.s @r0,fr0 */
        fr0 = rdf32(0x8c012b04u);
        /* 8c012a1c  mov #4,r0 */
        r0 = 0x4u;
        /* 8c012a1e  fmac fr0,fr1,fr2 */
        fr2 = sh4_fmac(fr0, fr1, fr2);
        /* 8c012a20  fmov.s fr2,@(r0,r15) */
        wrf32(r0 + r15, fr2);
        /* 8c012a22  jsr @r11; 8c012a24  add #68,r4 */
        r4 += 68u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        r0 = tc_call(r11, &a);
        fr0 = u2f(r0);
        r10 = sh4_r(10); r12 = sh4_r(12);
        /* 8c012a26  fsrra fr0 */
        fr0 = sh4_fsrra(fr0);
        /* 8c012a28  mov r15,r6 */
        /* 8c012a2a  mov #4,r0 */
        /* 8c012a2c  mov.l @(8,r15),r4 */
        r4 = rd32(r15 + 8u);
        /* 8c012a2e  add #68,r6 */
        r6 = r15 + 68u;
        /* 8c012a30  fmov.s @(r0,r15),fr10 */
        fr10 = rdf32(r15 + 0x4u);
        /* 8c012a32  fmov.s @r6+,fr7 */
        fr7 = rdf32(r6);
        r6 += 4u;
        /* 8c012a34  mov r12,r7 */
        /* 8c012a36  fmov.s @r4+,fr8 */
        fr8 = rdf32(r4);
        r4 += 4u;
        /* 8c012a38  add #36,r7 */
        r7 = r12 + 36u;
        /* 8c012a3a  fmov fr0,fr4 */
        /* 8c012a3c  fmul fr4,fr10 */
        fr10 = fr10 * fr0;
        /* 8c012a3e  fmov.s @r4+,fr9 */
        fr9 = rdf32(r4);
        r4 += 4u;
        /* 8c012a40  mov r7,r5 */
        /* 8c012a42  fmov.s @r6+,fr6 */
        fr6 = rdf32(r6);
        r6 += 4u;
        /* 8c012a44  add #8,r5 */
        r5 = r7 + 8u;
        /* 8c012a46  fmov.s @r4,fr5 */
        fr5 = rdf32(r4);
        /* 8c012a48  fmov.s @r6,fr4 */
        fr4 = rdf32(r6);
        /* 8c012a4a  fmov fr10,fr0 */
        fr0 = fr10;
        /* 8c012a4c  fmac fr0,fr7,fr8 */
        fr8 = sh4_fmac(fr0, fr7, fr8);
        /* 8c012a4e  fmac fr0,fr4,fr5 */
        fr5 = sh4_fmac(fr0, fr4, fr5);
        /* 8c012a50  fmac fr0,fr6,fr9 */
        fr9 = sh4_fmac(fr0, fr6, fr9);
        /* 8c012a52  fmov.s fr5,@r5 */
        wrf32(r5, fr5);
        /* 8c012a54  fmov.s fr9,@-r5 */
        r5 -= 4u;
        wrf32(r5, fr9);
        /* 8c012a56  fmov.s fr8,@r7 */
        wrf32(r7, fr8);
    }
    /* 8c012a58  mov #4,r0 */
    /* 8c012a5a  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x4u);
    /* 8c012a5c  mov.w @(0x8c012aec),r0 */
    r0 = 0x24cu;
    /* 8c012a5e  fmov.s fr3,@(r0,r10) */
    wrf32(r0 + r10, fr3);
    /* 8c012a60  add #80,r15 */
    r15 += 80u;
    /* 8c012a62  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c012a64  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c012a66  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c012a68  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c012a6a  rts; 8c012a6c  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
