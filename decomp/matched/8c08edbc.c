#include "tc_rt.h"

s32 fn_8c08edbc(s32 param_1, u32 param_2, u32 param_3, s32 param_4, s32 param_5)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r14 = 0, r15 = 0, t = 0, macl = 0, pr = 0;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    (void)param_5;
    r7 = (u32)param_4;
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r14 = sh4_r(14);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r14; (void)r15; (void)t; (void)macl; (void)pr;
    /* 8c08edbc  mov.l r14,@-r15 */
    r15 -= 4u;
    wr32(r15, r14);
    /* 8c08edbe  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c08edc0  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c08edc2  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c08edc4  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c08edc6  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c08edc8  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c08edca  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c08edcc  add #-4,r15 */
    r15 -= 4u;
    /* 8c08edce  mov.l @(4,r4),r13 */
    r13 = rd32((u32)param_1 + 4u);
    /* 8c08edd0  mov #68,r0 */
    /* 8c08edd2  mov.l @(36,r15),r10 */
    r10 = rd32(r15 + 36u);
    /* 8c08edd4  mov.l r13,@r15 */
    wr32(r15, r13);
    /* 8c08edd6  mov.l @r15,r12 */
    /* 8c08edd8  mov.l @(r0,r12),r12 */
    r12 = rd32(rd32(r15) + 0x44u);
    /* 8c08edda  mov r7,r0 */
    /* 8c08eddc  nop */
    /* 8c08edde  cmp/eq #2,r0 */
    t = r7 == 0x2u;
    /* 8c08ede0  bf/s 0x8c08edf8; 8c08ede2  mov.l @(4,r13),r13 */
    r13 = rd32(r13 + 4u);
    do {
        if (!t) {
            /* 8c08edf8  tst r7,r7 */
            t = r7 == 0;
            /* 8c08edfa  bf/s 0x8c08ee20; 8c08edfc  mov #0,r14 */
            r14 = 0x0u;
            if (t) {
                /* 8c08edfe  cmp/pz r10 */
                t = (s32)r10 >= 0;
                /* 8c08ee00  bf 0x8c08eecc */
                if (!t) {
                    /* 8c08eecc  bra 0x8c08ef20; 8c08eece  mov #-1,r0 */
                    r0 = 0xffffffffu;
                    break;
                }
                /* 8c08ee02  mov.l @(20,r4),r2 */
                r2 = rd32((u32)param_1 + 20u);
                /* 8c08ee04  cmp/ge r10,r2 */
                /* 8c08ee06  bt 0x8c08ee10 */
                if ((s32)r2 >= (s32)r10) {
                    /* 8c08ee10  cmp/gt r10,r2 */
                    /* 8c08ee12  bf 0x8c08ee1e */
                    if ((s32)r2 <= (s32)r10) {
                        /* 8c08ee1e  mov r14,r10 */
                        r10 = r14;
                    } else {
                        /* 8c08ee14  mov.l @(20,r4),r1 */
                        /* 8c08ee16  sub r10,r1 */
                        /* 8c08ee18  mov r1,r10 */
                        r10 = (rd32((u32)param_1 + 20u) - r10);
                        /* 8c08ee1a  bra 0x8c08ee20; 8c08ee1c  mov #-1,r7 */
                        r7 = 0xffffffffu;
                    }
                } else {
                    /* 8c08ee08  mov.l @(20,r4),r1 */
                    r1 = rd32((u32)param_1 + 20u);
                    /* 8c08ee0a  sub r1,r10 */
                    r10 -= r1;
                    /* 8c08ee0c  bra 0x8c08ee20; 8c08ee0e  mov #1,r7 */
                    r7 = 0x1u;
                }
            }
            /* 8c08ee20  tst r5,r5 */
            t = param_2 == 0;
            /* 8c08ee22  bt 0x8c08ee30 */
            if (!t) {
                /* 8c08ee24  tst r6,r6 */
                t = param_3 == 0;
                /* 8c08ee26  bt 0x8c08ee30 */
                if (!t) {
                    /* 8c08ee28  mov.l @(16,r4),r2 */
                    /* 8c08ee2a  add r7,r2 */
                    /* 8c08ee2c  cmp/pz r2 */
                    t = (s32)(rd32((u32)param_1 + 16u) + r7) >= 0;
                    /* 8c08ee2e  bt 0x8c08ee34 */
                    if (t) {
                        /* 8c08ee34  mov.l r14,@r5 */
                        wr32(param_2, r14);
                        /* 8c08ee36  mov.l r14,@r6 */
                        wr32(param_3, r14);
                        /* 8c08ee38  mov.l @(16,r4),r11 */
                        r11 = rd32((u32)param_1 + 16u);
                        /* 8c08ee3a  mov.l @(56,r12),r2 */
                        r2 = rd32(r12 + 56u);
                        /* 8c08ee3c  add r7,r11 */
                        r11 += r7;
                        /* 8c08ee3e  mov r11,r14 */
                        /* 8c08ee40  shll r14 */
                        r14 = r11 << 1;
                        /* 8c08ee42  mov r11,r3 */
                        /* 8c08ee44  add r3,r14 */
                        r14 += r11;
                        /* 8c08ee46  shll2 r14 */
                        r14 <<= 2;
                        /* 8c08ee48  mov r7,r0 */
                        /* 8c08ee4a  nop */
                        /* 8c08ee4c  cmp/eq #1,r0 */
                        t = r7 == 0x1u;
                        /* 8c08ee4e  bt/s 0x8c08ee56; 8c08ee50  add r2,r14 */
                        r14 += r2;
                        /* 8c08ee52  tst r7,r7 */
                        /* 8c08ee54  bf 0x8c08ee5e */
                        if (t || r7 == 0) {
                            /* 8c08ee56  mov #68,r0 */
                            /* 8c08ee58  mov.l @(r0,r12),r9 */
                            r9 = rd32(r12 + 0x44u);
                            /* 8c08ee5a  bra 0x8c08ee62; 8c08ee5c  sub r11,r9 */
                            r9 -= r11;
                        } else {
                            /* 8c08ee5e  mov r11,r9 */
                            /* 8c08ee60  add #1,r9 */
                            r9 = r11 + 1u;
                        }
                        /* 8c08ee62  mul.l r10,r7 */
                        macl = r7 * r10;
                        /* 8c08ee64  mov.l @(20,r4),r3 */
                        r3 = rd32((u32)param_1 + 20u);
                        /* 8c08ee66  mov r7,r8 */
                        /* 8c08ee68  shll r8 */
                        r8 = r7 << 1;
                        /* 8c08ee6a  sts macl,r2 */
                        /* 8c08ee6c  add r3,r2 */
                        r2 = macl + r3;
                        /* 8c08ee6e  mov r7,r3 */
                        /* 8c08ee70  add r3,r8 */
                        r8 += r7;
                        /* 8c08ee72  mov.l r2,@r15 */
                        wr32(r15, r2);
                        /* 8c08ee74  bra 0x8c08ee8a; 8c08ee76  shll2 r8 */
                        r8 <<= 2;
                        for (;;) {
                            /* 8c08ee8a  cmp/pl r9 */
                            t = (s32)r9 > 0;
                            /* 8c08ee8c  bt/s 0x8c08ee78; 8c08ee8e  add #-1,r9 */
                            r9 -= 1u;
                            if (!t) break;
                            /* 8c08ee78  mov.b @(8,r14),r0 */
                            /* 8c08ee7a  extu.b r0,r0 */
                            r0 = (u32)(s32)(s8)rd8(r14 + 8u) & 0xffu;
                            /* 8c08ee7c  cmp/eq r13,r0 */
                            /* 8c08ee7e  bf 0x8c08ee86 */
                            if (r0 == r13) {
                                /* 8c08ee80  add #-1,r10 */
                                r10 -= 1u;
                                /* 8c08ee82  cmp/pl r10 */
                                /* 8c08ee84  bf 0x8c08ee90 */
                                if ((s32)r10 <= 0) break;
                            }
                            /* 8c08ee86  add r7,r11 */
                            r11 += r7;
                            /* 8c08ee88  add r8,r14 */
                            r14 += r8;
                        }
                        /* 8c08ee90  mov.l @(16,r12),r0 */
                        r0 = rd32(r12 + 16u);
                        /* 8c08ee92  cmp/eq #5,r0 */
                        t = r0 == 0x5u;
                        /* 8c08ee94  bt/s 0x8c08eea0; 8c08ee96  mov r0,r7 */
                        r7 = r0;
                        /* 8c08ee98  mov r7,r0 */
                        /* 8c08ee9a  nop */
                        /* 8c08ee9c  cmp/eq #7,r0 */
                        /* 8c08ee9e  bf 0x8c08eebc */
                        if (t || r7 == 0x7u) {
                            /* 8c08eea0  mov.w @(0x8c08ef54),r0 */
                            /* 8c08eea2  mov.l @(r0,r12),r7 */
                            r7 = rd32(r12 + 0x1a8u);
                            /* 8c08eea4  cmp/ge r7,r11 */
                            t = (s32)r11 >= (s32)r7;
                            /* 8c08eea6  bt 0x8c08eecc */
                            if (t) {
                                /* 8c08eecc  bra 0x8c08ef20; 8c08eece  mov #-1,r0 */
                                r0 = 0xffffffffu;
                                break;
                            }
                            /* 8c08eea8  mov #68,r0 */
                            /* 8c08eeaa  mov.l @(r0,r12),r2 */
                            /* 8c08eeac  cmp/eq r2,r7 */
                            /* 8c08eeae  bf 0x8c08eed0 */
                            if (r7 == rd32(r12 + 0x44u)) {
                                /* 8c08eeb0  mov.b @(8,r14),r0 */
                                /* 8c08eeb2  extu.b r0,r0 */
                                /* 8c08eeb4  cmp/eq r13,r0 */
                                t = ((u32)(s32)(s8)rd8(r14 + 8u) & 0xffu) == r13;
                                /* 8c08eeb6  bt 0x8c08eed0 */
                                if (!t) {
                                    /* 8c08eeb8  bra 0x8c08eecc; 8c08eeba  nop */
                                    /* 8c08eecc  bra 0x8c08ef20; 8c08eece  mov #-1,r0 */
                                    r0 = 0xffffffffu;
                                    break;
                                }
                            }
                        } else {
                            /* 8c08eebc  mov #68,r0 */
                            /* 8c08eebe  mov.l @(r0,r12),r3 */
                            /* 8c08eec0  cmp/ge r3,r11 */
                            t = (s32)r11 >= (s32)rd32(r12 + 0x44u);
                            /* 8c08eec2  bt 0x8c08eecc */
                            if (t) {
                                /* 8c08eecc  bra 0x8c08ef20; 8c08eece  mov #-1,r0 */
                                r0 = 0xffffffffu;
                                break;
                            }
                            /* 8c08eec4  mov.b @(8,r14),r0 */
                            /* 8c08eec6  extu.b r0,r0 */
                            /* 8c08eec8  cmp/eq r13,r0 */
                            t = ((u32)(s32)(s8)rd8(r14 + 8u) & 0xffu) == r13;
                            /* 8c08eeca  bt 0x8c08eed0 */
                            if (!t) {
                                /* 8c08eecc  bra 0x8c08ef20; 8c08eece  mov #-1,r0 */
                                r0 = 0xffffffffu;
                                break;
                            }
                        }
                        /* 8c08eed0  mov #-1,r2 */
                        /* 8c08eed2  cmp/gt r2,r11 */
                        t = (s32)r11 > (s32)0xffffffffu;
                        /* 8c08eed4  bf 0x8c08ef1c */
                        if (t) {
                            /* 8c08eed6  mov.l @(4,r14),r1 */
                            /* 8c08eed8  mov.l r1,@r6 */
                            wr32(param_3, rd32(r14 + 4u));
                            /* 8c08eeda  mov.b @(9,r14),r0 */
                            /* 8c08eedc  extu.b r0,r0 */
                            r0 = (u32)(s32)(s8)rd8(r14 + 9u) & 0xffu;
                            /* 8c08eede  tst #0x02,r0 */
                            t = (r0 & 0x02u) == 0;
                            /* 8c08eee0  bt 0x8c08eee6 */
                            if (!t) {
                                /* 8c08eee2  bra 0x8c08ef20; 8c08eee4  mov #-4,r0 */
                                r0 = 0xfffffffcu;
                                break;
                            }
                            /* 8c08eee6  tst #0x01,r0 */
                            t = (r0 & 0x01u) == 0;
                            /* 8c08eee8  bf 0x8c08eeee */
                            if (t) {
                                /* 8c08eeea  bra 0x8c08ef20; 8c08eeec  mov #-2,r0 */
                                r0 = 0xfffffffeu;
                                break;
                            }
                            /* 8c08eeee  mov.l r11,@(16,r4) */
                            wr32((u32)param_1 + 16u, r11);
                            /* 8c08eef0  mov.l @r15,r2 */
                            /* 8c08eef2  mov.l r2,@(20,r4) */
                            wr32((u32)param_1 + 20u, rd32(r15));
                            /* 8c08eef4  mov.l @r6,r3 */
                            /* 8c08eef6  tst r3,r3 */
                            t = rd32(param_3) == 0;
                            /* 8c08eef8  bt 0x8c08ef1c */
                            if (!t) {
                                /* 8c08eefa  mov.l @r14,r1 */
                                r1 = rd32(r14);
                                /* 8c08eefc  mov.l @(12,r4),r3 */
                                r3 = rd32((u32)param_1 + 12u);
                                /* 8c08eefe  mov.l @(0x8c08ef58),r2 */
                                /* 8c08ef00  add r3,r1 */
                                r1 += r3;
                                /* 8c08ef02  jsr @r2; 8c08ef04  mov.l @(20,r12),r0 */
                                r0 = rd32(r12 + 20u);
                                sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13); sh4_set_r(14, r14); sh4_set_t(t);
                                a.rlo[0] = r0;
                                a.rlo[1] = r1;
                                r0 = tc_call(0x8c081b74u, &a);
                                r11 = sh4_r(11); r12 = sh4_r(12); r14 = sh4_r(14);
                                /* 8c08ef06  mov.l @(28,r12),r3 */
                                r3 = rd32(r12 + 28u);
                                /* 8c08ef08  add r3,r0 */
                                r0 += r3;
                                /* 8c08ef0a  mov.l r0,@r5 */
                                wr32(param_2, r0);
                                /* 8c08ef0c  mov.b @(9,r14),r0 */
                                /* 8c08ef0e  extu.b r0,r0 */
                                /* 8c08ef10  tst #0x04,r0 */
                                t = (((u32)(s32)(s8)rd8(r14 + 9u) & 0xffu) & 0x04u) == 0;
                                /* 8c08ef12  bt 0x8c08ef1c */
                                if (!t) {
                                    /* 8c08ef14  mov.l @r5,r2 */
                                    r2 = rd32(param_2);
                                    /* 8c08ef16  mov.l @(20,r12),r3 */
                                    r3 = rd32(r12 + 20u);
                                    /* 8c08ef18  add r3,r2 */
                                    r2 += r3;
                                    /* 8c08ef1a  mov.l r2,@r5 */
                                    wr32(param_2, r2);
                                }
                            }
                        }
                        /* 8c08ef1c  mov r11,r0 */
                        r0 = r11;
                        /* 8c08ef1e  nop */
                        break;
                    }
                }
            }
            /* 8c08ee30  bra 0x8c08ef20; 8c08ee32  mov #-5,r0 */
            r0 = 0xfffffffbu;
        } else {
            /* 8c08ede4  mov.l @(4,r4),r2 */
            /* 8c08ede6  mov #76,r0 */
            /* 8c08ede8  mov.l @(r0,r2),r3 */
            /* 8c08edea  mov #100,r0 */
            /* 8c08edec  mov.l r3,@(16,r4) */
            wr32((u32)param_1 + 16u, rd32(rd32((u32)param_1 + 4u) + 0x4cu));
            /* 8c08edee  mov.l @(4,r4),r2 */
            /* 8c08edf0  mov.l @(r0,r2),r3 */
            /* 8c08edf2  mov.l r3,@(20,r4) */
            wr32((u32)param_1 + 20u, rd32(rd32((u32)param_1 + 4u) + 0x64u));
            /* 8c08edf4  bra 0x8c08ef20; 8c08edf6  mov.l @(16,r4),r0 */
            r0 = rd32((u32)param_1 + 16u);
        }
    } while (0);
    /* 8c08ef20  add #4,r15 */
    r15 += 4u;
    /* 8c08ef22  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c08ef24  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c08ef26  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c08ef28  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c08ef2a  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c08ef2c  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c08ef2e  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    /* 8c08ef30  rts; 8c08ef32  mov.l @r15+,r14 */
    r14 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13); sh4_set_r(14, r14); sh4_set_t(t);
    return (s32)r0;
}
