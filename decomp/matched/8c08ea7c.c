#include "tc_rt.h"

/* The function's body, which calls itself: sp and ret_addr are r15 and PR on entry. */
static s32 body(u32 sp, u32 ret_addr, s32 param_1, u32 param_2, u32 param_3, s32 param_4)
{
    u32 r0 = 0, r2 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r14 = 0, r15 = 0, t = 0, pr = 0, fl_ = 0;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_1;
    r5 = (u32)param_2;
    r6 = (u32)param_3;
    r7 = (u32)param_4;
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r14 = sh4_r(14);
    r15 = sp;
    pr = ret_addr;
    (void)r0; (void)r2; (void)r4; (void)r5; (void)r6; (void)r7; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r14; (void)r15; (void)t; (void)pr; (void)fl_;
    /* 8c08ea7c  mov.l r14,@-r15 */
    r15 -= 4u;
    wr32(r15, r14);
    /* 8c08ea7e  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c08ea80  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c08ea82  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c08ea84  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c08ea86  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c08ea88  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c08ea8a  add #-12,r15 */
    r15 -= 12u;
    /* 8c08ea8c  mov r5,r12 */
    r12 = r5;
    /* 8c08ea8e  mov.l @(0x8c08eb34),r10 */
    r10 = 0x8c097186u;
    /* 8c08ea90  mov r15,r5 */
    /* 8c08ea92  mov r6,r11 */
    r11 = r6;
    /* 8c08ea94  add #4,r5 */
    r5 = r15 + 4u;
    /* 8c08ea96  mov r4,r14 */
    r14 = r4;
    /* 8c08ea98  mov #108,r0 */
    r0 = 0x6cu;
    /* 8c08ea9a  mov r7,r9 */
    r9 = r7;
    /* 8c08ea9c  mov #8,r6 */
    /* 8c08ea9e  jsr @r10; 8c08eaa0  mov.l @(r0,r14),r4 */
    r4 = rd32(r0 + r14);
    sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(14, r14);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = 0x8u;
    r0 = tc_call(0x8c097186u, &a);
    r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r14 = sh4_r(14);
    /* 8c08eaa2  cmp/eq #8,r0 */
    t = r0 == 0x8u;
    /* 8c08eaa4  bt/s 0x8c08eab4; 8c08eaa6  mov r0,r4 */
    r4 = r0;
    if (t) {
        /* 8c08eab4  mov.l @(0x8c08eb38),r3 */
        /* 8c08eab6  mov.l @(4,r15),r2 */
        r2 = rd32(r15 + 4u);
        /* 8c08eab8  cmp/eq r3,r2 */
        t = r2 == 0x5453494cu;
        /* 8c08eaba  mov.l r2,@r12 */
        wr32(r12, r2);
        /* 8c08eabc  bf/s 0x8c08eb68; 8c08eabe  mov.l @(8,r15),r13 */
        r13 = rd32(r15 + 8u);
        do {
            if (t) {
                /* 8c08eac0  mov #108,r0 */
                r0 = 0x6cu;
                /* 8c08eac2  mov r12,r5 */
                /* 8c08eac4  mov #4,r6 */
                /* 8c08eac6  jsr @r10; 8c08eac8  mov.l @(r0,r14),r4 */
                r4 = rd32(r0 + r14);
                sh4_set_r(13, r13); sh4_set_t(t);
                a.r[0] = r4;
                a.r[1] = r12;
                a.r[2] = 0x4u;
                r0 = tc_call(0x8c097186u, &a);
                r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13); r14 = sh4_r(14);
                /* 8c08eaca  cmp/eq #4,r0 */
                t = r0 == 0x4u;
                /* 8c08eacc  bt/s 0x8c08eadc; 8c08eace  mov r0,r4 */
                r4 = r0;
                if (!t) {
                    /* 8c08ead0  cmp/pz r4 */
                    t = (s32)r4 >= 0;
                    /* 8c08ead2  bf 0x8c08ead8 */
                    if (!t) {
                        /* 8c08ead8  bra 0x8c08ebbe; 8c08eada  nop */
                        /* 8c08ebbe  bra 0x8c08ebca; 8c08ebc0  mov r4,r0 */
                        r0 = r4;
                        fl_ = 1u;
                        break;
                    }
                    /* 8c08ead4  bra 0x8c08ebc2; 8c08ead6  nop */
                    /* 8c08ebc2  bra 0x8c08ebca; 8c08ebc4  mov #0,r0 */
                    r0 = 0x0u;
                    fl_ = 1u;
                    break;
                }
                /* 8c08eadc  mov.l @(0x8c08eb3c),r2 */
                /* 8c08eade  mov.l @r12,r4 */
                r4 = rd32(r12);
                /* 8c08eae0  cmp/eq r2,r4 */
                t = r4 == 0x69766f6du;
                /* 8c08eae2  bf/s 0x8c08eb68; 8c08eae4  add #-4,r13 */
                r13 -= 4u;
                if (t) {
                    /* 8c08eae6  mov.w @(0x8c08eb2a),r0 */
                    /* 8c08eae8  mov.l @(0x8c08eb40),r3 */
                    /* 8c08eaea  mov.l @(r0,r14),r1 */
                    /* 8c08eaec  tst r3,r1 */
                    t = (rd32(r14 + 0x80u) & 0x00010000u) == 0;
                    /* 8c08eaee  bt 0x8c08eaf8 */
                    if (t) {
                        /* 8c08eaf8  mov.l @(0x8c08eb44),r2 */
                        /* 8c08eafa  mov #108,r0 */
                        r0 = 0x6cu;
                        /* 8c08eafc  mov #1,r6 */
                        /* 8c08eafe  mov #0,r5 */
                        /* 8c08eb00  jsr @r2; 8c08eb02  mov.l @(r0,r14),r4 */
                        r4 = rd32(r0 + r14);
                        sh4_set_r(13, r13); sh4_set_t(t);
                        a.r[0] = r4;
                        a.r[1] = 0x0u;
                        a.r[2] = 0x1u;
                        r0 = tc_call(0x8c09733au, &a);
                        r12 = sh4_r(12); r13 = sh4_r(13); r14 = sh4_r(14);
                        /* 8c08eb04  mov.w @(0x8c08eb2c),r1 */
                        /* 8c08eb06  add r14,r1 */
                        /* 8c08eb08  mov.l r0,@r1 */
                        wr32((r14 + 0xc4u), r0);
                    } else {
                        /* 8c08eaf0  mov.w @(0x8c08eb2c),r0 */
                        r0 = 0xc4u;
                        /* 8c08eaf2  mov #4,r2 */
                        r2 = 0x4u;
                        /* 8c08eaf4  bra 0x8c08eb0a; 8c08eaf6  mov.l r2,@(r0,r14) */
                        wr32(r0 + r14, r2);
                    }
                    /* 8c08eb0a  mov.w @(0x8c08eb2e),r0 */
                    /* 8c08eb0c  mov.l @(r0,r14),r4 */
                    r4 = rd32(r14 + 0xc0u);
                    /* 8c08eb0e  mov.l r4,@r15 */
                    wr32(r15, r4);
                    /* 8c08eb10  mov.l @(16,r4),r4 */
                    r4 = rd32(r4 + 16u);
                    /* 8c08eb12  mov r4,r0 */
                    /* 8c08eb14  nop */
                    /* 8c08eb16  cmp/eq #5,r0 */
                    t = r4 == 0x5u;
                    /* 8c08eb18  bt 0x8c08eb22 */
                    if (!t) {
                        /* 8c08eb1a  mov r4,r0 */
                        /* 8c08eb1c  nop */
                        /* 8c08eb1e  cmp/eq #7,r0 */
                        t = r4 == 0x7u;
                        /* 8c08eb20  bf 0x8c08eb4c */
                        if (!t) {
                            /* 8c08eb4c  mov.w @(0x8c08ebfa),r0 */
                            /* 8c08eb4e  mov.l @(r0,r14),r2 */
                            /* 8c08eb50  mov #68,r0 */
                            /* 8c08eb52  mov.l @(r0,r2),r3 */
                            /* 8c08eb54  tst r3,r3 */
                            t = rd32(rd32(r14 + 0xc0u) + 0x44u) == 0;
                            /* 8c08eb56  bf 0x8c08ebc2 */
                            if (!t) {
                                /* 8c08ebc2  bra 0x8c08ebca; 8c08ebc4  mov #0,r0 */
                                r0 = 0x0u;
                                fl_ = 1u;
                                break;
                            }
                            /* 8c08eb58  mov.l @(0x8c08ebfc),r3 */
                            /* 8c08eb5a  mov #108,r0 */
                            r0 = 0x6cu;
                            /* 8c08eb5c  mov #1,r6 */
                            /* 8c08eb5e  mov r13,r5 */
                            /* 8c08eb60  jsr @r3; 8c08eb62  mov.l @(r0,r14),r4 */
                            r4 = rd32(r0 + r14);
                            sh4_set_r(13, r13); sh4_set_t(t);
                            a.r[0] = r4;
                            a.r[1] = r13;
                            a.r[2] = 0x1u;
                            r0 = tc_call(0x8c09733au, &a);
                            r9 = sh4_r(9); r11 = sh4_r(11); r12 = sh4_r(12); r14 = sh4_r(14); t = sh4_t();
                            /* 8c08eb64  bra 0x8c08eb98; 8c08eb66  nop */
                            break;
                        }
                    }
                    /* 8c08eb22  mov.l @(0x8c08eb48),r3 */
                    /* 8c08eb24  mov.l r3,@r12 */
                    wr32(r12, 0x31786469u);
                    /* 8c08eb26  bra 0x8c08ebca; 8c08eb28  mov #4,r0 */
                    r0 = 0x4u;
                    fl_ = 1u;
                    break;
                }
            }
            /* 8c08eb68  mov.l @r12,r3 */
            /* 8c08eb6a  mov.l @(0x8c08ec00),r2 */
            /* 8c08eb6c  cmp/eq r2,r3 */
            t = rd32(r12) == 0x31786469u;
            /* 8c08eb6e  bt 0x8c08ebc6 */
            if (!t) {
                /* 8c08eb70  mov.l @r12,r2 */
                /* 8c08eb72  mov.l @(0x8c08ec04),r3 */
                /* 8c08eb74  cmp/eq r3,r2 */
                t = rd32(r12) == 0x78646469u;
                /* 8c08eb76  bt 0x8c08ebc6 */
                if (!t) {
                    /* 8c08eb78  mov.l @r12,r2 */
                    /* 8c08eb7a  mov.l @(0x8c08ec08),r3 */
                    /* 8c08eb7c  cmp/eq r3,r2 */
                    t = rd32(r12) == 0x4b4e554au;
                    /* 8c08eb7e  bf 0x8c08eba6 */
                    if (t) {
                        /* 8c08eb80  mov #108,r0 */
                        r0 = 0x6cu;
                        /* 8c08eb82  mov r11,r5 */
                        /* 8c08eb84  mov r13,r6 */
                        /* 8c08eb86  jsr @r10; 8c08eb88  mov.l @(r0,r14),r4 */
                        r4 = rd32(r0 + r14);
                        sh4_set_r(13, r13); sh4_set_t(t);
                        a.r[0] = r4;
                        a.r[1] = r11;
                        a.r[2] = r13;
                        r0 = tc_call(0x8c097186u, &a);
                        r9 = sh4_r(9); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13); r14 = sh4_r(14);
                        /* 8c08eb8a  mov r0,r4 */
                        r4 = r0;
                        /* 8c08eb8c  cmp/eq r13,r4 */
                        t = r0 == r13;
                        /* 8c08eb8e  bt 0x8c08eb98 */
                        if (t) break;
                        /* 8c08eb90  cmp/pz r4 */
                        t = (s32)r4 >= 0;
                        /* 8c08eb92  bt 0x8c08ebc2 */
                        if (t) {
                            /* 8c08ebc2  bra 0x8c08ebca; 8c08ebc4  mov #0,r0 */
                            r0 = 0x0u;
                            fl_ = 1u;
                            break;
                        }
                        /* 8c08eb94  bra 0x8c08ebbe; 8c08eb96  nop */
                        /* 8c08ebbe  bra 0x8c08ebca; 8c08ebc0  mov r4,r0 */
                        r0 = r4;
                        fl_ = 1u;
                        break;
                    }
                    /* 8c08eba6  cmp/gt r9,r13 */
                    t = (s32)r13 > (s32)r9;
                    /* 8c08eba8  bt 0x8c08ebc2 */
                    if (t) {
                        /* 8c08ebc2  bra 0x8c08ebca; 8c08ebc4  mov #0,r0 */
                        r0 = 0x0u;
                        fl_ = 1u;
                        break;
                    }
                    /* 8c08ebaa  mov #108,r0 */
                    r0 = 0x6cu;
                    /* 8c08ebac  mov r11,r5 */
                    /* 8c08ebae  mov r13,r6 */
                    /* 8c08ebb0  jsr @r10; 8c08ebb2  mov.l @(r0,r14),r4 */
                    r4 = rd32(r0 + r14);
                    sh4_set_r(13, r13); sh4_set_t(t);
                    a.r[0] = r4;
                    a.r[1] = r11;
                    a.r[2] = r13;
                    r0 = tc_call(0x8c097186u, &a);
                    r13 = sh4_r(13);
                    /* 8c08ebb4  mov r0,r4 */
                    r4 = r0;
                    /* 8c08ebb6  cmp/eq r13,r4 */
                    t = r0 == r13;
                    /* 8c08ebb8  bt 0x8c08ebc6 */
                    if (!t) {
                        /* 8c08ebba  cmp/pz r4 */
                        t = (s32)r4 >= 0;
                        /* 8c08ebbc  bt 0x8c08ebc2 */
                        if (t) {
                            /* 8c08ebc2  bra 0x8c08ebca; 8c08ebc4  mov #0,r0 */
                            r0 = 0x0u;
                            fl_ = 1u;
                            break;
                        }
                        /* 8c08ebbe  bra 0x8c08ebca; 8c08ebc0  mov r4,r0 */
                        r0 = r4;
                        fl_ = 1u;
                        break;
                    }
                }
            }
            /* 8c08ebc6  mov r13,r0 */
            r0 = r13;
            /* 8c08ebc8  nop */
            fl_ = 1u;
            break;
        } while (0);
        if (fl_ == 1u) {
            fl_ = 0u;
        } else {
            /* 8c08eb98  mov r12,r5 */
            r5 = r12;
            /* 8c08eb9a  mov r11,r6 */
            r6 = r11;
            /* 8c08eb9c  mov r9,r7 */
            r7 = r9;
            /* 8c08eb9e  bsr 0x8c08ea7c; 8c08eba0  mov r14,r4 */
            r4 = r14;
            sh4_set_t(t);
            r0 = (u32)body(r15, 0x8c08eba2u, (s32)r4, r5, r6, (s32)r7);
            t = sh4_t();
            /* 8c08eba2  bra 0x8c08ebca; 8c08eba4  nop */
        }
    } else {
        /* 8c08eaa8  cmp/pz r4 */
        t = (s32)r4 >= 0;
        /* 8c08eaaa  bf 0x8c08eab0 */
        if (!t) {
            /* 8c08eab0  bra 0x8c08ebbe; 8c08eab2  nop */
            /* 8c08ebbe  bra 0x8c08ebca; 8c08ebc0  mov r4,r0 */
            r0 = r4;
        } else {
            /* 8c08eaac  bra 0x8c08ebc2; 8c08eaae  nop */
            /* 8c08ebc2  bra 0x8c08ebca; 8c08ebc4  mov #0,r0 */
            r0 = 0x0u;
        }
    }
    /* 8c08ebca  add #12,r15 */
    r15 += 12u;
    /* 8c08ebcc  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c08ebce  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c08ebd0  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c08ebd2  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c08ebd4  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c08ebd6  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    /* 8c08ebd8  rts; 8c08ebda  mov.l @r15+,r14 */
    r14 = rd32(r15);
    r15 += 4u;
    sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13); sh4_set_r(14, r14); sh4_set_t(t);
    return (s32)r0;
}

s32 fn_8c08ea7c(s32 param_1, u32 param_2, u32 param_3, s32 param_4)
{
    return body(0x8cffe000u, 0x8cfff000u, param_1, param_2, param_3, param_4);
}
