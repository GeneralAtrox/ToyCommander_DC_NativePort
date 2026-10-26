#include "tc_rt.h"

void fn_8c04b328(u32 param_r4, u32 param_r5, u32 param_r6, f32 param_fr4)
{
    u32 r0 = 0, r1 = 0, r3 = 0, r7 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, fl_ = 0;
    f32 fr0 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f;
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    (void)r0; (void)r1; (void)r3; (void)r7; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)fl_; (void)fr0; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8;
    /* 8c04b328  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c04b32a  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c04b32c  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c04b32e  add #-4,r15 */
    r15 -= 4u;
    /* 8c04b330  mov r4,r7 */
    /* 8c04b332  mov #4,r0 */
    /* 8c04b334  add #44,r7 */
    r7 = param_r4 + 44u;
    /* 8c04b336  fmov.s @(r0,r7),fr5 */
    fr5 = rdf32(r7 + 0x4u);
    /* 8c04b338  mov #8,r0 */
    /* 8c04b33a  fmov.s @(r0,r7),fr6 */
    fr6 = rdf32(r7 + 0x8u);
    /* 8c04b33c  mov r4,r0 */
    /* 8c04b33e  nop */
    /* 8c04b340  mov.b @r0,r0 */
    /* 8c04b342  and #0x01,r0 */
    /* 8c04b344  extu.w r0,r0 */
    /* 8c04b346  tst r0,r0 */
    /* 8c04b348  bt 0x8c04b3e0 */
    do {
        if ((((u32)(s32)(s8)rd8(param_r4) & 0x01u) & 0xffffu) != 0) {
            /* 8c04b34a  mov.b @(3,r4),r0 */
            /* 8c04b34c  mov #1,r3 */
            /* 8c04b34e  extu.b r0,r0 */
            r0 = (u32)(s32)(s8)rd8(param_r4 + 3u) & 0xffu;
            /* 8c04b350  cmp/gt r3,r0 */
            /* 8c04b352  bf 0x8c04b3e0 */
            if ((s32)r0 > (s32)0x1u) {
                /* 8c04b354  mov r4,r7 */
                /* 8c04b356  add #44,r7 */
                r7 = param_r4 + 44u;
                /* 8c04b358  fmov.s @r7,fr3 */
                /* 8c04b35a  fcmp/gt fr4,fr3 */
                /* 8c04b35c  bt 0x8c04b374 */
                if (!(rdf32(r7) > fr4)) {
                    /* 8c04b35e  mov.b @(3,r4),r0 */
                    /* 8c04b360  extu.b r0,r0 */
                    /* 8c04b362  add #-1,r0 */
                    r0 = ((u32)(s32)(s8)rd8(param_r4 + 3u) & 0xffu) - 1u;
                    /* 8c04b364  mov r0,r3 */
                    r3 = r0;
                    /* 8c04b366  shll r0 */
                    r0 <<= 1;
                    /* 8c04b368  add r3,r0 */
                    r0 += r3;
                    /* 8c04b36a  shll2 r0 */
                    r0 <<= 2;
                    /* 8c04b36c  add r7,r0 */
                    r0 += r7;
                    /* 8c04b36e  fmov.s @r0,fr3 */
                    /* 8c04b370  fcmp/gt fr3,fr4 */
                    /* 8c04b372  bf 0x8c04b380 */
                    if (!(fr4 > rdf32(r0))) {
                        /* 8c04b380  mov r4,r7 */
                        /* 8c04b382  add #44,r7 */
                        r7 = param_r4 + 44u;
                        /* 8c04b384  mov.l r7,@r15 */
                        wr32(r15, r7);
                        /* 8c04b386  add #12,r7 */
                        r7 += 12u;
                        /* 8c04b388  mov r7,r11 */
                        r11 = r7;
                        /* 8c04b38a  mov r7,r13 */
                        r13 = r7;
                        /* 8c04b38c  mov.l @r15,r7 */
                        r7 = rd32(r15);
                        /* 8c04b38e  mov #8,r0 */
                        r0 = 0x8u;
                        /* 8c04b390  mov #1,r12 */
                        r12 = 0x1u;
                        for (;;) {
                            /* 8c04b392  mov r12,r3 */
                            /* 8c04b394  shll r3 */
                            r3 = r12 << 1;
                            /* 8c04b396  mov r12,r2 */
                            /* 8c04b398  mov r4,r1 */
                            /* 8c04b39a  add r2,r3 */
                            r3 += r12;
                            /* 8c04b39c  add #44,r1 */
                            r1 = param_r4 + 44u;
                            /* 8c04b39e  shll2 r3 */
                            r3 <<= 2;
                            /* 8c04b3a0  add r1,r3 */
                            r3 += r1;
                            /* 8c04b3a2  fmov.s @r3,fr3 */
                            /* 8c04b3a4  fcmp/gt fr3,fr4 */
                            /* 8c04b3a6  bt 0x8c04b3d4 */
                            if (!(fr4 > rdf32(r3))) {
                                fl_ = 2u;
                                break;
                            }
                            /* 8c04b3d4  add #1,r12 */
                            r12 += 1u;
                            /* 8c04b3d6  cmp/ge r0,r12 */
                            t = (s32)r12 >= (s32)r0;
                            /* 8c04b3d8  add #12,r11 */
                            r11 += 12u;
                            /* 8c04b3da  add #12,r13 */
                            r13 += 12u;
                            /* 8c04b3dc  bf/s 0x8c04b392; 8c04b3de  add #12,r7 */
                            r7 += 12u;
                            if (t) {
                                fl_ = 1u;
                                break;
                            }
                        }
                        if (fl_ == 2u) {
                            fl_ = 0u;
                        } else if (fl_ == 1u) {
                            fl_ = 0u;
                            break;
                        }
                        /* 8c04b3a8  fmov.s @r7,fr8 */
                        fr8 = rdf32(r7);
                        /* 8c04b3aa  mov #4,r0 */
                        /* 8c04b3ac  fmov.s @r11,fr7 */
                        fr7 = rdf32(r11);
                        /* 8c04b3ae  fldi0 fr3 */
                        fr3 = 0.0f;
                        /* 8c04b3b0  fsub fr8,fr7 */
                        fr7 = fr7 - fr8;
                        /* 8c04b3b2  fmov.s @(r0,r7),fr5 */
                        fr5 = rdf32(r7 + 0x4u);
                        /* 8c04b3b4  mov #8,r0 */
                        r0 = 0x8u;
                        /* 8c04b3b6  fcmp/eq fr3,fr7 */
                        t = fr7 == fr3;
                        /* 8c04b3b8  bt/s 0x8c04b3e0; 8c04b3ba  fmov.s @(r0,r7),fr6 */
                        fr6 = rdf32(r0 + r7);
                        if (t) break;
                        /* 8c04b3bc  fsub fr8,fr4 */
                        fr4 = fr4 - fr8;
                        /* 8c04b3be  mov #4,r0 */
                        /* 8c04b3c0  fmov.s @(r0,r13),fr8 */
                        /* 8c04b3c2  mov #8,r0 */
                        /* 8c04b3c4  fsub fr5,fr8 */
                        fr8 = rdf32(r13 + 0x4u) - fr5;
                        /* 8c04b3c6  fdiv fr7,fr4 */
                        fr4 = fr4 / fr7;
                        /* 8c04b3c8  fmov.s @(r0,r13),fr7 */
                        /* 8c04b3ca  fsub fr6,fr7 */
                        fr7 = rdf32(r13 + 0x8u) - fr6;
                        /* 8c04b3cc  fmov fr4,fr0 */
                        fr0 = fr4;
                        /* 8c04b3ce  fmac fr0,fr7,fr6 */
                        fr6 = sh4_fmac(fr0, fr7, fr6);
                        /* 8c04b3d0  bra 0x8c04b3e0; 8c04b3d2  fmac fr0,fr8,fr5 */
                        fr5 = sh4_fmac(fr0, fr8, fr5);
                        break;
                    }
                }
                /* 8c04b374  mov #8,r0 */
                /* 8c04b376  fldi0 fr3 */
                fr3 = 0.0f;
                /* 8c04b378  fmov.s fr3,@r5 */
                wrf32(param_r5, fr3);
                /* 8c04b37a  fmov.s @(r0,r4),fr2 */
                fr2 = rdf32(param_r4 + 0x8u);
                /* 8c04b37c  bra 0x8c04b3ea; 8c04b37e  fmov.s fr2,@r6 */
                wrf32(param_r6, fr2);
                fl_ = 3u;
                break;
            }
        }
    } while (0);
    if (fl_ == 3u) {
        fl_ = 0u;
    } else {
        /* 8c04b3e0  mov #8,r0 */
        /* 8c04b3e2  fmov.s fr5,@r5 */
        wrf32(param_r5, fr5);
        /* 8c04b3e4  fmov.s @(r0,r4),fr3 */
        /* 8c04b3e6  fadd fr6,fr3 */
        fr3 = rdf32(param_r4 + 0x8u) + fr6;
        /* 8c04b3e8  fmov.s fr3,@r6 */
        wrf32(param_r6, fr3);
    }
    /* 8c04b3ea  add #4,r15 */
    r15 += 4u;
    /* 8c04b3ec  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c04b3ee  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c04b3f0  rts; 8c04b3f2  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
