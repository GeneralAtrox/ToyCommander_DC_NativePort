#include "tc_rt.h"

void fn_8c022260(s32 param_r4, s32 param_r5, f32 param_fr4)
{
    u32 r0 = 0, r2 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0;
    f32 fr0 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r5 = (u32)param_r5;
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r4; (void)r5; (void)r6; (void)r7; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fr0; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10;
    /* 8c022260  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c022262  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c022264  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c022266  add #-20,r15 */
    r15 -= 20u;
    /* 8c022268  tst r4,r4 */
    t = r4 == 0;
    /* 8c02226a  bt/s 0x8c022322; 8c02226c  fmov.s fr4,@r15 */
    wrf32(r15, fr4);
    /* 8c02226e  tst r5,r5 */
    /* 8c022270  bt 0x8c022322 */
    /* 8c022272  fmov.s @r15,fr2 */
    /* 8c022274  fldi0 fr3 */
    /* 8c022276  fcmp/gt fr3,fr2 */
    /* 8c022278  bf 0x8c022322 */
    if ((!t && r5 != 0) && rdf32(r15) > (0.0f)) {
        /* 8c02227a  mov r4,r0 */
        /* 8c02227c  nop */
        /* 8c02227e  cmp/eq #-1,r0 */
        /* 8c022280  bf 0x8c022286 */
        if (r4 == 0xffffffffu) {
            /* 8c022282  mov.l @(0x8c022334),r3 */
            /* 8c022284  mov.l @r3,r4 */
            r4 = rd32(0x8c0a72bcu);
        }
        /* 8c022286  mov.l @(0x8c022338),r2 */
        /* 8c022288  mov r4,r6 */
        /* 8c02228a  mov.w @(0x8c02232c),r1 */
        /* 8c02228c  add #-1,r6 */
        r6 = r4 - 1u;
        /* 8c02228e  mov.l @r2,r0 */
        r0 = rd32(0x8c0c78a0u);
        /* 8c022290  shll2 r6 */
        r6 <<= 2;
        /* 8c022292  mov #4,r7 */
        r7 = 0x4u;
        /* 8c022294  mov.l r0,@(4,r15) */
        wr32(r15 + 4u, r0);
        /* 8c022296  mov.l @(r0,r1),r0 */
        /* 8c022298  mov.l @(r0,r6),r6 */
        r6 = rd32(rd32(r0 + 0x1c8u) + r6);
        /* 8c02229a  mov.w @(0x8c02232e),r0 */
        /* 8c02229c  mov.l @(r0,r6),r3 */
        /* 8c02229e  mov.l @r3,r2 */
        r2 = rd32(rd32(r6 + 0x100u));
        /* 8c0222a0  cmp/ge r7,r2 */
        /* 8c0222a2  bf 0x8c022322 */
        if ((s32)r2 >= (s32)0x4u) {
            /* 8c0222a4  mov.w @(0x8c02232c),r1 */
            /* 8c0222a6  mov r5,r4 */
            /* 8c0222a8  mov.l @(4,r15),r0 */
            /* 8c0222aa  add #-1,r4 */
            /* 8c0222ac  shll2 r4 */
            /* 8c0222ae  mov.l @(r0,r1),r0 */
            /* 8c0222b0  mov.l @(r0,r4),r4 */
            r4 = rd32(rd32(rd32(r15 + 4u) + 0x1c8u) + ((r5 - 1u) << 2));
            /* 8c0222b2  mov.w @(0x8c02232e),r0 */
            /* 8c0222b4  mov.l @(r0,r4),r3 */
            /* 8c0222b6  mov.l @r3,r2 */
            r2 = rd32(rd32(r4 + 0x100u));
            /* 8c0222b8  cmp/ge r7,r2 */
            /* 8c0222ba  bf 0x8c022322 */
            if ((s32)r2 >= (s32)r7) {
                /* 8c0222bc  mov.w @(0x8c022330),r0 */
                /* 8c0222be  mov r15,r7 */
                /* 8c0222c0  add #8,r7 */
                r7 = r15 + 8u;
                /* 8c0222c2  mov.l @(0x8c022340),r2 */
                /* 8c0222c4  mov.l @(r0,r4),r12 */
                r12 = rd32(r4 + 0x108u);
                /* 8c0222c6  mov r7,r5 */
                /* 8c0222c8  mov.l @(r0,r6),r13 */
                r13 = rd32(r6 + 0x108u);
                /* 8c0222ca  add #8,r5 */
                r5 = r7 + 8u;
                /* 8c0222cc  mov r12,r6 */
                /* 8c0222ce  add #36,r6 */
                r6 = r12 + 36u;
                /* 8c0222d0  mov r13,r4 */
                /* 8c0222d2  add #36,r4 */
                r4 = r13 + 36u;
                /* 8c0222d4  fmov.s @r6+,fr6 */
                fr6 = rdf32(r6);
                r6 += 4u;
                /* 8c0222d6  fmov.s @r4+,fr9 */
                fr9 = rdf32(r4);
                r4 += 4u;
                /* 8c0222d8  fmov.s @r6+,fr7 */
                fr7 = rdf32(r6);
                r6 += 4u;
                /* 8c0222da  fmov.s @r4+,fr8 */
                fr8 = rdf32(r4);
                r4 += 4u;
                /* 8c0222dc  fsub fr6,fr9 */
                fr9 = fr9 - fr6;
                /* 8c0222de  fmov.s @r6,fr4 */
                fr4 = rdf32(r6);
                /* 8c0222e0  fmov.s @r4,fr5 */
                fr5 = rdf32(r4);
                /* 8c0222e2  fsub fr7,fr8 */
                fr8 = fr8 - fr7;
                /* 8c0222e4  mov r15,r4 */
                r4 = r15;
                /* 8c0222e6  fsub fr4,fr5 */
                fr5 = fr5 - fr4;
                /* 8c0222e8  fmov.s fr5,@r5 */
                wrf32(r5, fr5);
                /* 8c0222ea  fmov.s fr8,@-r5 */
                r5 -= 4u;
                wrf32(r5, fr8);
                /* 8c0222ec  mov r15,r5 */
                /* 8c0222ee  fmov.s fr9,@r7 */
                wrf32(r7, fr9);
                /* 8c0222f0  add #8,r5 */
                r5 = r15 + 8u;
                /* 8c0222f2  jsr @r2; 8c0222f4  add #8,r4 */
                r4 += 8u;
                sh4_set_r(12, r12); sh4_set_r(13, r13);
                a.r[0] = r4;
                a.r[1] = r5;
                r0 = tc_call(0x8c0612f4u, &a);
                r12 = sh4_r(12); r13 = sh4_r(13);
                /* 8c0222f6  mov r12,r4 */
                /* 8c0222f8  mov r15,r6 */
                /* 8c0222fa  add #36,r4 */
                r4 = r12 + 36u;
                /* 8c0222fc  fmov.s @r15,fr10 */
                fr10 = rdf32(r15);
                /* 8c0222fe  add #8,r6 */
                r6 = r15 + 8u;
                /* 8c022300  fmov.s @r4+,fr8 */
                fr8 = rdf32(r4);
                r4 += 4u;
                /* 8c022302  fmov.s @r6+,fr7 */
                fr7 = rdf32(r6);
                r6 += 4u;
                /* 8c022304  mov r13,r7 */
                /* 8c022306  fmov.s @r4+,fr9 */
                fr9 = rdf32(r4);
                r4 += 4u;
                /* 8c022308  add #36,r7 */
                r7 = r13 + 36u;
                /* 8c02230a  fmov.s @r6+,fr6 */
                fr6 = rdf32(r6);
                r6 += 4u;
                /* 8c02230c  mov r7,r5 */
                /* 8c02230e  fmov.s @r4,fr5 */
                fr5 = rdf32(r4);
                /* 8c022310  add #8,r5 */
                r5 = r7 + 8u;
                /* 8c022312  fmov.s @r6,fr4 */
                fr4 = rdf32(r6);
                /* 8c022314  fmov fr10,fr0 */
                fr0 = fr10;
                /* 8c022316  fmac fr0,fr7,fr8 */
                fr8 = sh4_fmac(fr0, fr7, fr8);
                /* 8c022318  fmac fr0,fr4,fr5 */
                fr5 = sh4_fmac(fr0, fr4, fr5);
                /* 8c02231a  fmac fr0,fr6,fr9 */
                fr9 = sh4_fmac(fr0, fr6, fr9);
                /* 8c02231c  fmov.s fr5,@r5 */
                wrf32(r5, fr5);
                /* 8c02231e  fmov.s fr9,@-r5 */
                r5 -= 4u;
                wrf32(r5, fr9);
                /* 8c022320  fmov.s fr8,@r7 */
                wrf32(r7, fr8);
            }
        }
    }
    /* 8c022322  add #20,r15 */
    r15 += 20u;
    /* 8c022324  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c022326  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c022328  rts; 8c02232a  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
