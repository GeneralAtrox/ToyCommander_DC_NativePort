#include "tc_rt.h"

s32 fn_8c08d638(u32 param_1, s32 param_2)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r14 = 0, r15 = 0, t = 0, pr = 0, arg_s0 = 0;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_1;
    r5 = (u32)param_2;
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r14 = sh4_r(14);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r14; (void)r15; (void)t; (void)pr; (void)arg_s0;
    /* 8c08d638  mov.l r14,@-r15 */
    r15 -= 4u;
    wr32(r15, r14);
    /* 8c08d63a  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c08d63c  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c08d63e  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c08d640  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c08d642  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c08d644  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c08d646  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c08d648  add #-4,r15 */
    r15 -= 4u;
    /* 8c08d64a  mov.w @(0x8c08d6a6),r8 */
    r8 = 0x7d2u;
    /* 8c08d64c  mov r5,r3 */
    /* 8c08d64e  tst r3,r3 */
    t = r5 == 0;
    /* 8c08d650  mov r4,r14 */
    r14 = r4;
    /* 8c08d652  mov.l r5,@r15 */
    wr32(r15, r5);
    /* 8c08d654  bt/s 0x8c08d67c; 8c08d656  mov #0,r12 */
    r12 = 0x0u;
    if (!t) {
        /* 8c08d658  mov.w @(0x8c08d6a8),r0 */
        /* 8c08d65a  mov.l @(r0,r14),r4 */
        r4 = rd32(r14 + 0x1c4u);
        /* 8c08d65c  cmp/eq r8,r4 */
        t = r4 == r8;
        /* 8c08d65e  bt 0x8c08d666 */
        if (!t) {
            /* 8c08d660  mov.w @(0x8c08d6aa),r2 */
            /* 8c08d662  cmp/eq r2,r4 */
            t = r4 == 0x7deu;
            /* 8c08d664  bf 0x8c08d67c */
            if (!t) goto L_8c08d67c;
        }
        /* 8c08d666  mov.l @(0x8c08d6b4),r2 */
        /* 8c08d668  mov #-1,r5 */
        r5 = 0xffffffffu;
        /* 8c08d66a  jsr @r2; 8c08d66c  mov.l @(8,r14),r4 */
        r4 = rd32(r14 + 8u);
        sh4_set_r(8, r8); sh4_set_r(12, r12); sh4_set_r(14, r14); sh4_set_t(t);
        a.r[0] = r4;
        a.r[1] = 0xffffffffu;
        a.r[2] = 0;
        a.r[3] = 0;
        a.s[0] = 0;
        r0 = tc_call(0x8c098b7cu, &a);
        r14 = sh4_r(14);
        /* 8c08d66e  mov.w @(0x8c08d6ac),r1 */
        /* 8c08d670  add r14,r1 */
        /* 8c08d672  mov.l r0,@r1 */
        wr32((r14 + 0x1b4u), r0);
        /* 8c08d674  mov #76,r0 */
        /* 8c08d676  mov.l @(r0,r14),r3 */
        r3 = rd32(r14 + 0x4cu);
        /* 8c08d678  jsr @r3; 8c08d67a  mov r14,r4 */
        r4 = r14;
        a.r[0] = r14;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.s[0] = rd32(r15);
        r0 = tc_call(r3, &a);
        r8 = sh4_r(8); r12 = sh4_r(12); r14 = sh4_r(14);
    }
L_8c08d67c:;
    /* 8c08d67c  mov.l @r15,r0 */
    r0 = rd32(r15);
    /* 8c08d67e  cmp/eq #0,r0 */
    /* 8c08d680  bt 0x8c08d6b8 */
    if (r0 != 0x0u) {
        /* 8c08d682  mov.w @(0x8c08d6ae),r1 */
        /* 8c08d684  cmp/eq r1,r0 */
        t = r0 == 0x200u;
        /* 8c08d686  bt 0x8c08d778 */
        if (t) goto L_8c08d778;
        /* 8c08d688  mov.w @(0x8c08d6b0),r1 */
        /* 8c08d68a  cmp/eq r1,r0 */
        t = r0 == 0x400u;
        /* 8c08d68c  bf 0x8c08d692 */
        if (t) {
            /* 8c08d68e  bra 0x8c08d78e; 8c08d690  nop */
            goto L_8c08d78e;
        }
        /* 8c08d692  cmp/eq #4,r0 */
        t = r0 == 0x4u;
        /* 8c08d694  bf 0x8c08d69a */
        if (t) {
            /* 8c08d696  bra 0x8c08d7a4; 8c08d698  nop */
            goto L_8c08d7a4;
        }
        /* 8c08d69a  cmp/eq #8,r0 */
        t = r0 == 0x8u;
        /* 8c08d69c  bf 0x8c08d6a2 */
        if (t) {
            /* 8c08d69e  bra 0x8c08d7ba; 8c08d6a0  nop */
            goto L_8c08d7ba;
        }
        /* 8c08d6a2  bra 0x8c08d7d4; 8c08d6a4  nop */
        goto L_8c08d7d4;
    }
    /* 8c08d6b8  mov.w @(0x8c08d6d2),r0 */
    /* 8c08d6ba  mov.l @(r0,r14),r0 */
    /* 8c08d6bc  mov.w @(0x8c08d6d4),r1 */
    /* 8c08d6be  sub r1,r0 */
    r0 = rd32(r14 + 0x1c4u) - 0x7d2u;
    /* 8c08d6c0  mov #14,r1 */
    /* 8c08d6c2  cmp/hs r1,r0 */
    t = r0 >= 0xeu;
    /* 8c08d6c4  bt 0x8c08d76c */
    if (!t) {
        /* 8c08d6c6  shll r0 */
        t = r0 >> 31; r0 <<= 1;
        /* 8c08d6c8  mov r0,r1 */
        /* 8c08d6ca  mova @(0x8c08d6d8),r0 */
        /* 8c08d6cc  mov.w @(r0,r1),r0 */
        r0 = (u32)(s32)(s16)rd16(r0 + 0x8c08d6d8u);
        /* 8c08d6ce  braf r0; 8c08d6d0  nop */
        { u32 g_ = r0 + 0x8c08d6d2u;
        switch (g_) {
        case 0x8c08d6f4u: goto L_8c08d6f4;
        case 0x8c08d702u: goto L_8c08d702;
        case 0x8c08d714u: goto L_8c08d714;
        case 0x8c08d718u: goto L_8c08d718;
        case 0x8c08d71eu: goto L_8c08d71e;
        case 0x8c08d740u: goto L_8c08d740;
        case 0x8c08d76cu: goto L_8c08d76c;
        default: break;
        }
        sh4_set_r(8, r8); sh4_set_r(12, r12); sh4_set_r(14, r14); sh4_set_t(t);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.s[0] = rd32(r15);
        r0 = tc_call(g_, &a);
        return (s32)r0;
        }
    L_8c08d6f4:;
        /* 8c08d6f4  bsr 0x8c08d400; 8c08d6f6  mov r14,r4 */
        r4 = r14;
        sh4_set_r(8, r8); sh4_set_r(12, r12); sh4_set_r(14, r14); sh4_set_t(t);
        a.r[0] = r14;
        a.r[1] = 0;
        a.r[2] = 0;
        a.r[3] = 0;
        a.s[0] = 0;
        r0 = tc_call(0x8c08d400u, &a);
        r8 = sh4_r(8); r12 = sh4_r(12); r14 = sh4_r(14);
        /* 8c08d6f8  mov r0,r4 */
        r4 = r0;
        /* 8c08d6fa  cmp/pz r4 */
        t = (s32)r0 >= 0;
        /* 8c08d6fc  bt 0x8c08d702 */
        if (!t) {
            /* 8c08d6fe  bra 0x8c08d8f2; 8c08d700  nop */
            goto L_8c08d8f2;
        }
    L_8c08d702:;
        /* 8c08d702  mov #72,r0 */
        /* 8c08d704  mov.l @(r0,r14),r3 */
        r3 = rd32(r14 + 0x48u);
        /* 8c08d706  jsr @r3; 8c08d708  mov r14,r4 */
        r4 = r14;
        sh4_set_r(8, r8); sh4_set_r(12, r12); sh4_set_r(14, r14); sh4_set_t(t);
        a.r[0] = r14;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.s[0] = rd32(r15);
        r0 = tc_call(r3, &a);
        r8 = sh4_r(8); r14 = sh4_r(14); t = sh4_t();
        /* 8c08d70a  mov.w @(0x8c08d7c6),r0 */
        /* 8c08d70c  mov #0,r3 */
        /* 8c08d70e  mov.l r8,@(r0,r14) */
        wr32(r14 + 0x1c4u, r8);
        /* 8c08d710  add #-4,r0 */
        /* 8c08d712  mov.l r3,@(r0,r14) */
        wr32(r14 + 0x1c0u, 0x0u);
    L_8c08d714:;
        /* 8c08d714  bra 0x8c08d7d4; 8c08d716  mov r8,r12 */
        r12 = r8;
        goto L_8c08d7d4;
    L_8c08d718:;
        /* 8c08d718  mov.w @(0x8c08d7c6),r0 */
        r0 = 0x1c4u;
        /* 8c08d71a  bra 0x8c08da80; 8c08d71c  mov.l @(r0,r14),r0 */
        r0 = rd32(r0 + r14);
        goto L_8c08da80;
    L_8c08d71e:;
        /* 8c08d71e  mov #80,r0 */
        /* 8c08d720  mov.l @(r0,r14),r3 */
        r3 = rd32(r14 + 0x50u);
        /* 8c08d722  jsr @r3; 8c08d724  mov r14,r4 */
        r4 = r14;
        sh4_set_r(8, r8); sh4_set_r(12, r12); sh4_set_r(14, r14); sh4_set_t(t);
        a.r[0] = r14;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.s[0] = rd32(r15);
        r0 = tc_call(r3, &a);
        r14 = sh4_r(14);
        /* 8c08d726  mov #72,r0 */
        /* 8c08d728  mov.l @(r0,r14),r3 */
        r3 = rd32(r14 + 0x48u);
        /* 8c08d72a  jsr @r3; 8c08d72c  mov r14,r4 */
        r4 = r14;
        a.r[0] = r14;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.s[0] = rd32(r15);
        r0 = tc_call(r3, &a);
        r8 = sh4_r(8); r12 = sh4_r(12); r14 = sh4_r(14);
        /* 8c08d72e  mov.w @(0x8c08d7c8),r3 */
        /* 8c08d730  cmp/eq r3,r0 */
        t = r0 == 0xfffff841u;
        /* 8c08d732  bf 0x8c08d766 */
        if (!t) goto L_8c08d766;
        /* 8c08d734  mov.w @(0x8c08d7c6),r1 */
        /* 8c08d736  mov.w @(0x8c08d7ca),r0 */
        r0 = 0x7d3u;
        /* 8c08d738  add r14,r1 */
        /* 8c08d73a  mov.l r0,@r1 */
        wr32((r14 + 0x1c4u), 0x7d3u);
        /* 8c08d73c  bra 0x8c08da80; 8c08d73e  nop */
        goto L_8c08da80;
    L_8c08d740:;
        /* 8c08d740  mov.l @(0x8c08d7d0),r2 */
        /* 8c08d742  jsr @r2; 8c08d744  mov r14,r4 */
        r4 = r14;
        sh4_set_r(8, r8); sh4_set_r(12, r12); sh4_set_r(14, r14); sh4_set_t(t);
        a.r[0] = r14;
        a.r[1] = 0;
        a.r[2] = 0;
        a.r[3] = 0;
        a.s[0] = 0;
        r0 = tc_call(0x8c0974d8u, &a);
        r14 = sh4_r(14);
        /* 8c08d746  cmp/pz r0 */
        t = (s32)r0 >= 0;
        /* 8c08d748  bt 0x8c08d756 */
        if (!t) {
            /* 8c08d74a  mov.w @(0x8c08d7c6),r1 */
            /* 8c08d74c  mov.w @(0x8c08d7cc),r0 */
            r0 = 0xfffff842u;
            /* 8c08d74e  add r14,r1 */
            /* 8c08d750  mov.l r0,@r1 */
            wr32((r14 + 0x1c4u), 0xfffff842u);
            /* 8c08d752  bra 0x8c08da80; 8c08d754  nop */
            goto L_8c08da80;
        }
        /* 8c08d756  mov #80,r0 */
        /* 8c08d758  mov.l @(r0,r14),r3 */
        r3 = rd32(r14 + 0x50u);
        /* 8c08d75a  jsr @r3; 8c08d75c  mov r14,r4 */
        r4 = r14;
        sh4_set_t(t);
        a.r[0] = r14;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.s[0] = rd32(r15);
        r0 = tc_call(r3, &a);
        r14 = sh4_r(14);
        /* 8c08d75e  mov #72,r0 */
        /* 8c08d760  mov.l @(r0,r14),r3 */
        r3 = rd32(r14 + 0x48u);
        /* 8c08d762  jsr @r3; 8c08d764  mov r14,r4 */
        r4 = r14;
        a.r[0] = r14;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.s[0] = rd32(r15);
        r0 = tc_call(r3, &a);
        r8 = sh4_r(8); r12 = sh4_r(12); r14 = sh4_r(14); t = sh4_t();
    L_8c08d766:;
        /* 8c08d766  mov.w @(0x8c08d7c6),r0 */
        r0 = 0x1c4u;
        /* 8c08d768  bra 0x8c08d7d4; 8c08d76a  mov.l r8,@(r0,r14) */
        wr32(r0 + r14, r8);
        goto L_8c08d7d4;
    }
L_8c08d76c:;
    /* 8c08d76c  mov.w @(0x8c08d7c6),r1 */
    /* 8c08d76e  mov.w @(0x8c08d7cc),r0 */
    r0 = 0xfffff842u;
    /* 8c08d770  add r14,r1 */
    /* 8c08d772  mov.l r0,@r1 */
    wr32((r14 + 0x1c4u), 0xfffff842u);
    /* 8c08d774  bra 0x8c08da80; 8c08d776  nop */
    goto L_8c08da80;
L_8c08d778:;
    /* 8c08d778  mov r14,r4 */
    r4 = r14;
    /* 8c08d77a  add #4,r15 */
    r15 += 4u;
    /* 8c08d77c  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c08d77e  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c08d780  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c08d782  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c08d784  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c08d786  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c08d788  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    /* 8c08d78a  bra 0x8c08d4ac; 8c08d78c  mov.l @r15+,r14 */
    r14 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13); sh4_set_r(14, r14); sh4_set_t(t);
    a.r[0] = r4;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.s[0] = 0;
    r0 = tc_call(0x8c08d4acu, &a);
    return (s32)r0;
L_8c08d78e:;
    /* 8c08d78e  mov r14,r4 */
    r4 = r14;
    /* 8c08d790  add #4,r15 */
    r15 += 4u;
    /* 8c08d792  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c08d794  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c08d796  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c08d798  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c08d79a  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c08d79c  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c08d79e  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    /* 8c08d7a0  bra 0x8c08d540; 8c08d7a2  mov.l @r15+,r14 */
    r14 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13); sh4_set_r(14, r14); sh4_set_t(t);
    a.r[0] = r4;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.s[0] = 0;
    r0 = tc_call(0x8c08d540u, &a);
    return (s32)r0;
L_8c08d7a4:;
    /* 8c08d7a4  mov r14,r4 */
    r4 = r14;
    /* 8c08d7a6  add #4,r15 */
    r15 += 4u;
    /* 8c08d7a8  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c08d7aa  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c08d7ac  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c08d7ae  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c08d7b0  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c08d7b2  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c08d7b4  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    /* 8c08d7b6  bra 0x8c08d48c; 8c08d7b8  mov.l @r15+,r14 */
    r14 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13); sh4_set_r(14, r14); sh4_set_t(t);
    a.r[0] = r4;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.s[0] = 0;
    r0 = tc_call(0x8c08d48cu, &a);
    return (s32)r0;
L_8c08d7ba:;
    /* 8c08d7ba  mov.w @(0x8c08d7c6),r1 */
    /* 8c08d7bc  mov.w @(0x8c08d7ca),r0 */
    r0 = 0x7d3u;
    /* 8c08d7be  add r14,r1 */
    /* 8c08d7c0  mov.l r0,@r1 */
    wr32((r14 + 0x1c4u), 0x7d3u);
    /* 8c08d7c2  bra 0x8c08da80; 8c08d7c4  nop */
    goto L_8c08da80;
L_8c08d7d4:;
    /* 8c08d7d4  mov.l @(0x8c08d868),r13 */
    r13 = 0x8c1138c4u;
    /* 8c08d7d6  mov #8,r9 */
    r9 = 0x8u;
    /* 8c08d7d8  mov.l @(0x8c08d864),r10 */
    r10 = 0x8c09774cu;
L_8c08d7da:;
    /* 8c08d7da  mov.l @(0x8c08d86c),r3 */
    /* 8c08d7dc  jsr @r3; 8c08d7de  mov.l @r14,r4 */
    r4 = rd32(r14);
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(12, r12); sh4_set_r(13, r13); sh4_set_r(14, r14); sh4_set_t(t);
    a.r[0] = r4;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.s[0] = 0;
    r0 = tc_call(0x8c09932au, &a);
    r14 = sh4_r(14);
    /* 8c08d7e0  cmp/eq #6,r0 */
    t = r0 == 0x6u;
    /* 8c08d7e2  bt 0x8c08d7ee */
    if (!t) {
        /* 8c08d7e4  mov.l @(0x8c08d86c),r3 */
        /* 8c08d7e6  jsr @r3; 8c08d7e8  mov.l @r14,r4 */
        r4 = rd32(r14);
        sh4_set_t(t);
        a.r[0] = r4;
        a.r[1] = 0;
        a.r[2] = 0;
        a.r[3] = 0;
        a.s[0] = 0;
        r0 = tc_call(0x8c09932au, &a);
        r14 = sh4_r(14);
        /* 8c08d7ea  cmp/eq #7,r0 */
        t = r0 == 0x7u;
        /* 8c08d7ec  bf 0x8c08d810 */
        if (!t) goto L_8c08d810;
    }
    /* 8c08d7ee  mov.l @(0x8c08d870),r3 */
    /* 8c08d7f0  jsr @r3; 8c08d7f2  mov.l @(8,r14),r4 */
    r4 = rd32(r14 + 8u);
    sh4_set_t(t);
    a.r[0] = r4;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.s[0] = 0;
    r0 = tc_call(0x8c099316u, &a);
    /* 8c08d7f4  mov.l @(0x8c08d874),r2 */
    /* 8c08d7f6  mov r0,r4 */
    r4 = r0;
    /* 8c08d7f8  jsr @r2; 8c08d7fa  mov #0,r5 */
    r5 = 0x0u;
    a.r[0] = r4;
    a.r[1] = 0x0u;
    a.r[2] = 0;
    a.r[3] = 0;
    a.s[0] = 0;
    r0 = tc_call(0x8c097114u, &a);
    r14 = sh4_r(14);
    /* 8c08d7fc  tst r0,r0 */
    t = r0 == 0;
    /* 8c08d7fe  bt 0x8c08d810 */
    if (!t) {
        /* 8c08d800  mov.w @(0x8c08d85c),r0 */
        /* 8c08d802  mov #-2,r6 */
        r6 = 0xfffffffeu;
        /* 8c08d804  mov.l @(0x8c08d878),r3 */
        /* 8c08d806  mov.l @(r0,r14),r5 */
        r5 = rd32(r14 + 0x1d8u);
        /* 8c08d808  jsr @r3; 8c08d80a  mov.l @r14,r4 */
        r4 = rd32(r14);
        sh4_set_t(t);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = 0xfffffffeu;
        a.r[3] = 0;
        a.s[0] = 0;
        r0 = tc_call(0x8c098a14u, &a);
        r14 = sh4_r(14);
        /* 8c08d80c  cmp/pz r0 */
        t = (s32)r0 >= 0;
        /* 8c08d80e  bf 0x8c08d856 */
        if (!t) goto L_8c08d856;
    }
L_8c08d810:;
    /* 8c08d810  mov #80,r0 */
    /* 8c08d812  mov.l @(r0,r14),r3 */
    r3 = rd32(r14 + 0x50u);
    /* 8c08d814  jsr @r3; 8c08d816  mov r14,r4 */
    r4 = r14;
    sh4_set_t(t);
    a.r[0] = r14;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.s[0] = rd32(r15);
    r0 = tc_call(r3, &a);
    r14 = sh4_r(14);
    /* 8c08d818  mov r0,r4 */
    /* 8c08d81a  mov.w @(0x8c08d85e),r0 */
    /* 8c08d81c  mov.l @(r0,r14),r3 */
    /* 8c08d81e  cmp/gt r4,r3 */
    t = (s32)rd32(r14 + 0x1c0u) > (s32)r0;
    /* 8c08d820  bf 0x8c08d826 */
    if (t) {
        /* 8c08d822  bra 0x8c08da80; 8c08d824  mov #0,r0 */
        r0 = 0x0u;
        goto L_8c08da80;
    }
    /* 8c08d826  mov #68,r0 */
    /* 8c08d828  mov.l @(r0,r14),r3 */
    r3 = rd32(r14 + 0x44u);
    /* 8c08d82a  add #80,r0 */
    /* 8c08d82c  mov.l @(r0,r14),r5 */
    r5 = rd32(r14 + 0x94u);
    /* 8c08d82e  jsr @r3; 8c08d830  mov r14,r4 */
    r4 = r14;
    sh4_set_t(t);
    a.r[0] = r14;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.s[0] = rd32(r15);
    r0 = tc_call(r3, &a);
    r14 = sh4_r(14);
    /* 8c08d832  mov.l @(0x8c08d86c),r3 */
    /* 8c08d834  jsr @r3; 8c08d836  mov.l @r14,r4 */
    r4 = rd32(r14);
    a.r[0] = r4;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.s[0] = 0;
    r0 = tc_call(0x8c09932au, &a);
    r14 = sh4_r(14);
    /* 8c08d838  tst r0,r0 */
    t = r0 == 0;
    /* 8c08d83a  bt 0x8c08d846 */
    if (!t) {
        /* 8c08d83c  mov.l @(0x8c08d86c),r3 */
        /* 8c08d83e  jsr @r3; 8c08d840  mov.l @r14,r4 */
        r4 = rd32(r14);
        sh4_set_t(t);
        a.r[0] = r4;
        a.r[1] = 0;
        a.r[2] = 0;
        a.r[3] = 0;
        a.s[0] = 0;
        r0 = tc_call(0x8c09932au, &a);
        r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r12 = sh4_r(12); r13 = sh4_r(13); r14 = sh4_r(14);
        /* 8c08d842  cmp/eq #5,r0 */
        t = r0 == 0x5u;
        /* 8c08d844  bf 0x8c08d87c */
        if (!t) goto L_8c08d87c;
    }
    /* 8c08d846  mov.w @(0x8c08d85c),r0 */
    /* 8c08d848  mov #-2,r6 */
    r6 = 0xfffffffeu;
    /* 8c08d84a  mov.l @(0x8c08d878),r3 */
    /* 8c08d84c  mov.l @(r0,r14),r5 */
    r5 = rd32(r14 + 0x1d8u);
    /* 8c08d84e  jsr @r3; 8c08d850  mov.l @r14,r4 */
    r4 = rd32(r14);
    sh4_set_t(t);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = 0xfffffffeu;
    a.r[3] = 0;
    a.s[0] = 0;
    r0 = tc_call(0x8c098a14u, &a);
    r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r12 = sh4_r(12); r13 = sh4_r(13); r14 = sh4_r(14);
    /* 8c08d852  cmp/pz r0 */
    t = (s32)r0 >= 0;
    /* 8c08d854  bt 0x8c08d87c */
    if (t) goto L_8c08d87c;
L_8c08d856:;
    /* 8c08d856  mov.w @(0x8c08d860),r0 */
    r0 = 0xfffff838u;
    /* 8c08d858  bra 0x8c08da80; 8c08d85a  nop */
    goto L_8c08da80;
L_8c08d87c:;
    /* 8c08d87c  mov #116,r0 */
    /* 8c08d87e  mov.l @(r0,r14),r3 */
    /* 8c08d880  cmp/pz r3 */
    t = (s32)rd32(r14 + 0x74u) >= 0;
    /* 8c08d882  bt 0x8c08d8ac */
    if (!t) {
        /* 8c08d884  mov.w @(0x8c08d940),r5 */
        /* 8c08d886  mov r14,r6 */
        /* 8c08d888  mov.l @(0x8c08d950),r3 */
        /* 8c08d88a  mov #1,r1 */
        /* 8c08d88c  add r14,r5 */
        r5 = 0x84u + r14;
        /* 8c08d88e  mov.l r1,@-r15 */
        r15 -= 4u;
        wr32(r15, 0x1u);
        /* 8c08d890  mov r1,r7 */
        r7 = 0x1u;
        /* 8c08d892  add #124,r6 */
        r6 = r14 + 124u;
        /* 8c08d894  jsr @r3; 8c08d896  mov.l @(8,r14),r4 */
        r4 = rd32(r14 + 8u);
        sh4_set_t(t);
        arg_s0 = rd32(r15);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = 0x1u;
        a.s[0] = arg_s0;
        r0 = tc_call(0x8c08edbcu, &a);
        r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r12 = sh4_r(12); r13 = sh4_r(13); r14 = sh4_r(14);
        /* 8c08d898  mov #116,r1 */
        /* 8c08d89a  add r14,r1 */
        /* 8c08d89c  mov.l r0,@r1 */
        wr32((r14 + 0x74u), r0);
        /* 8c08d89e  mov #116,r0 */
        /* 8c08d8a0  mov.l @(r0,r14),r0 */
        r0 = rd32(r14 + 0x74u);
        /* 8c08d8a2  cmp/eq #-1,r0 */
        t = r0 == 0xffffffffu;
        /* 8c08d8a4  bf/s 0x8c08d8ac; 8c08d8a6  add #4,r15 */
        r15 += 4u;
        if (t) {
            /* 8c08d8a8  bra 0x8c08da3a; 8c08d8aa  nop */
            goto L_8c08da3a;
        }
    }
    /* 8c08d8ac  mov #116,r0 */
    /* 8c08d8ae  mov.l @(r0,r14),r2 */
    /* 8c08d8b0  mov #-1,r3 */
    /* 8c08d8b2  cmp/gt r3,r2 */
    t = (s32)rd32(r14 + 0x74u) > (s32)0xffffffffu;
    /* 8c08d8b4  bt 0x8c08d8ba */
    if (!t) {
        /* 8c08d8b6  bra 0x8c08da68; 8c08d8b8  nop */
        goto L_8c08da68;
    }
    /* 8c08d8ba  mov #80,r0 */
    /* 8c08d8bc  mov.l @(r0,r14),r2 */
    r2 = rd32(r14 + 0x50u);
    /* 8c08d8be  jsr @r2; 8c08d8c0  mov r14,r4 */
    r4 = r14;
    sh4_set_t(t);
    a.r[0] = r14;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.s[0] = rd32(r15);
    r0 = tc_call(r2, &a);
    r10 = sh4_r(10); r11 = sh4_r(11); r13 = sh4_r(13); r14 = sh4_r(14);
    /* 8c08d8c2  mov r0,r4 */
    r4 = r0;
    /* 8c08d8c4  mov.w @(0x8c08d942),r0 */
    /* 8c08d8c6  mov r4,r2 */
    /* 8c08d8c8  mov.l @(r0,r14),r3 */
    /* 8c08d8ca  mov.w @(0x8c08d944),r0 */
    /* 8c08d8cc  sub r3,r2 */
    /* 8c08d8ce  mov.l r2,@r13 */
    wr32(r13, (r4 - rd32(r14 + 0x1c0u)));
    /* 8c08d8d0  mov.b @(r0,r14),r0 */
    /* 8c08d8d2  tst #0x08,r0 */
    /* 8c08d8d4  bf 0x8c08d966 */
    if (((u32)(s32)(s8)rd8(r14 + 0xbbu) & 0x08u) != 0) goto L_8c08d966;
    /* 8c08d8d6  mov.w @(0x8c08d946),r0 */
    /* 8c08d8d8  mov.l @r13,r3 */
    r3 = rd32(r13);
    /* 8c08d8da  mov.l @(r0,r14),r1 */
    /* 8c08d8dc  shll r1 */
    r1 = rd32(r14 + 0xa0u) << 1;
    /* 8c08d8de  cmp/hi r1,r3 */
    t = r3 > r1;
    /* 8c08d8e0  bf 0x8c08d8f6 */
    if (!t) goto L_8c08d8f6;
    /* 8c08d8e2  bsr 0x8c08d588; 8c08d8e4  mov r14,r4 */
    r4 = r14;
    sh4_set_t(t);
    a.r[0] = r14;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.s[0] = 0;
    r0 = tc_call(0x8c08d588u, &a);
    r8 = sh4_r(8); r14 = sh4_r(14);
    /* 8c08d8e6  mov r0,r4 */
    r4 = r0;
    /* 8c08d8e8  cmp/eq r8,r4 */
    t = r0 == r8;
    /* 8c08d8ea  bt 0x8c08d8f2 */
    if (!t) {
        /* 8c08d8ec  mov.w @(0x8c08d948),r0 */
        r0 = 0xfffff843u;
        /* 8c08d8ee  bra 0x8c08da80; 8c08d8f0  nop */
        goto L_8c08da80;
    }
L_8c08d8f2:;
    /* 8c08d8f2  bra 0x8c08da80; 8c08d8f4  mov r4,r0 */
    r0 = r4;
    goto L_8c08da80;
L_8c08d8f6:;
    /* 8c08d8f6  mov.w @(0x8c08d94a),r0 */
    /* 8c08d8f8  mov.l @r13,r2 */
    /* 8c08d8fa  mov.l @(r0,r14),r3 */
    /* 8c08d8fc  cmp/hs r3,r2 */
    /* 8c08d8fe  bt 0x8c08d908 */
    /* 8c08d900  mov.w @(0x8c08d94c),r0 */
    /* 8c08d902  mov.b @(r0,r14),r0 */
    /* 8c08d904  tst #0x80,r0 */
    /* 8c08d906  bt 0x8c08d966 */
    if (rd32(r13) >= rd32(r14 + 0x20cu) || ((u32)(s32)(s8)rd8(r14 + 0xb8u) & 0x80u) != 0) {
        /* 8c08d908  mov.l @r13,r3 */
        /* 8c08d90a  tst r3,r3 */
        t = rd32(r13) == 0;
        /* 8c08d90c  bf/s 0x8c08d91c; 8c08d90e  mov r4,r11 */
        r11 = r4;
        if (t) {
            /* 8c08d910  mov.w @(0x8c08d94c),r3 */
            /* 8c08d912  add r14,r3 */
            r3 = 0xb8u + r14;
            /* 8c08d914  mov.b @r3,r0 */
            /* 8c08d916  and #0x7f,r0 */
            r0 = (u32)(s32)(s8)rd8(r3) & 0x7fu;
            /* 8c08d918  bra 0x8c08d966; 8c08d91a  mov.b r0,@r3 */
            wr8(r3, (u8)r0);
        } else {
            /* 8c08d91c  mov.w @(0x8c08d94c),r1 */
            /* 8c08d91e  add r14,r1 */
            r1 = 0xb8u + r14;
            /* 8c08d920  mov.b @r1,r0 */
            /* 8c08d922  or #0x80,r0 */
            /* 8c08d924  mov.b r0,@r1 */
            wr8(r1, (u8)((u32)(s32)(s8)rd8(r1) | 0x80u));
        L_8c08d926:;
            /* 8c08d926  mov.l @(0x8c08d954),r3 */
            /* 8c08d928  mov #0,r5 */
            /* 8c08d92a  mov r11,r6 */
            r6 = r11;
            /* 8c08d92c  jsr @r3; 8c08d92e  mov.l @(8,r14),r4 */
            r4 = rd32(r14 + 8u);
            sh4_set_r(11, r11); sh4_set_t(t);
            a.r[0] = r4;
            a.r[1] = 0x0u;
            a.r[2] = r11;
            a.r[3] = 0;
            a.s[0] = 0;
            r0 = tc_call(0x8c098c40u, &a);
            r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r13 = sh4_r(13); r14 = sh4_r(14);
            /* 8c08d930  mov r0,r4 */
            r4 = r0;
            /* 8c08d932  cmp/pz r4 */
            /* 8c08d934  bf 0x8c08d966 */
            if ((s32)r0 >= 0) {
                /* 8c08d936  tst r9,r4 */
                /* 8c08d938  bt 0x8c08d958 */
                if ((r4 & r9) != 0) {
                    /* 8c08d93a  mov.w @(0x8c08d94e),r0 */
                    r0 = 0x208u;
                    /* 8c08d93c  bra 0x8c08d966; 8c08d93e  mov.l r11,@(r0,r14) */
                    wr32(r0 + r14, r11);
                } else {
                    /* 8c08d958  add #-1,r11 */
                    r11 -= 1u;
                    /* 8c08d95a  cmp/pz r11 */
                    /* 8c08d95c  bf 0x8c08d966 */
                    if ((s32)r11 >= 0) {
                        /* 8c08d95e  mov.w @(0x8c08da50),r0 */
                        /* 8c08d960  mov.l @(r0,r14),r2 */
                        /* 8c08d962  cmp/gt r2,r11 */
                        t = (s32)r11 > (s32)rd32(r14 + 0x1c0u);
                        /* 8c08d964  bt 0x8c08d926 */
                        if (t) goto L_8c08d926;
                    }
                }
            }
        }
    }
L_8c08d966:;
    /* 8c08d966  mov.w @(0x8c08da52),r0 */
    /* 8c08d968  mov.l @(r0,r14),r1 */
    /* 8c08d96a  add #-72,r0 */
    /* 8c08d96c  mov.l @(r0,r14),r3 */
    /* 8c08d96e  cmp/ge r1,r3 */
    /* 8c08d970  bf 0x8c08d982 */
    if ((s32)rd32(r14 + 0x1c0u) >= (s32)rd32(r14 + 0x208u)) {
        /* 8c08d972  mov.w @(0x8c08da54),r2 */
        /* 8c08d974  mov #0,r3 */
        /* 8c08d976  mov.w @(0x8c08da52),r0 */
        /* 8c08d978  add r14,r2 */
        r2 = 0xb8u + r14;
        /* 8c08d97a  mov.l r3,@(r0,r14) */
        wr32(r14 + 0x208u, 0x0u);
        /* 8c08d97c  mov.b @r2,r0 */
        /* 8c08d97e  and #0xbf,r0 */
        /* 8c08d980  mov.b r0,@r2 */
        wr8(r2, (u8)((u32)(s32)(s8)rd8(r2) & 0xbfu));
    }
    /* 8c08d982  mov.w @(0x8c08da52),r0 */
    /* 8c08d984  mov.l @(r0,r14),r3 */
    /* 8c08d986  tst r3,r3 */
    t = rd32(r14 + 0x208u) == 0;
    /* 8c08d988  bf 0x8c08d9be */
    if (t) {
        /* 8c08d98a  mov.w @(0x8c08da56),r0 */
        /* 8c08d98c  mov.l @r13,r1 */
        /* 8c08d98e  mov.l @(r0,r14),r3 */
        /* 8c08d990  cmp/hs r3,r1 */
        t = rd32(r13) >= rd32(r14 + 0x20cu);
        /* 8c08d992  bt 0x8c08d9a4 */
        if (!t) {
            /* 8c08d994  mov.w @(0x8c08da54),r0 */
            /* 8c08d996  mov.b @(r0,r14),r0 */
            /* 8c08d998  tst #0x40,r0 */
            t = ((u32)(s32)(s8)rd8(r14 + 0xb8u) & 0x40u) == 0;
            /* 8c08d99a  movt r5 */
            r5 = t;
            /* 8c08d99c  jsr @r10; 8c08d99e  mov r14,r4 */
            r4 = r14;
            sh4_set_r(11, r11); sh4_set_t(t);
            a.r[0] = r14;
            a.r[1] = r5;
            a.r[2] = 0;
            a.r[3] = 0;
            a.s[0] = 0;
            r0 = tc_call(0x8c09774cu, &a);
            r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r13 = sh4_r(13); r14 = sh4_r(14);
            /* 8c08d9a0  bra 0x8c08d9f4; 8c08d9a2  mov r0,r12 */
            r12 = r0;
            goto L_8c08d9f4;
        }
        /* 8c08d9a4  mov.w @(0x8c08da50),r0 */
        /* 8c08d9a6  mov #0,r5 */
        /* 8c08d9a8  mov.l @(0x8c08da60),r3 */
        /* 8c08d9aa  mov.l @(r0,r14),r6 */
        r6 = rd32(r14 + 0x1c0u);
        /* 8c08d9ac  jsr @r3; 8c08d9ae  mov.l @(8,r14),r4 */
        r4 = rd32(r14 + 8u);
        sh4_set_r(11, r11); sh4_set_t(t);
        a.r[0] = r4;
        a.r[1] = 0x0u;
        a.r[2] = r6;
        a.r[3] = 0;
        a.s[0] = 0;
        r0 = tc_call(0x8c098c40u, &a);
        r9 = sh4_r(9); r10 = sh4_r(10); r14 = sh4_r(14);
        /* 8c08d9b0  tst r9,r0 */
        t = (r0 & r9) == 0;
        /* 8c08d9b2  bf 0x8c08d9ce */
        if (!t) goto L_8c08d9ce;
        /* 8c08d9b4  mov #0,r5 */
        r5 = 0x0u;
        /* 8c08d9b6  jsr @r10; 8c08d9b8  mov r14,r4 */
        r4 = r14;
        sh4_set_t(t);
        a.r[0] = r14;
        a.r[1] = 0x0u;
        a.r[2] = 0;
        a.r[3] = 0;
        a.s[0] = 0;
        r0 = tc_call(0x8c09774cu, &a);
        r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r13 = sh4_r(13); r14 = sh4_r(14);
        /* 8c08d9ba  bra 0x8c08d9f4; 8c08d9bc  mov r0,r12 */
        r12 = r0;
        goto L_8c08d9f4;
    }
    /* 8c08d9be  mov.w @(0x8c08da50),r0 */
    /* 8c08d9c0  mov #0,r5 */
    r5 = 0x0u;
    /* 8c08d9c2  mov.l @(0x8c08da60),r3 */
    /* 8c08d9c4  mov.l @(r0,r14),r6 */
    r6 = rd32(r14 + 0x1c0u);
    /* 8c08d9c6  jsr @r3; 8c08d9c8  mov.l @(8,r14),r4 */
    r4 = rd32(r14 + 8u);
    sh4_set_r(11, r11); sh4_set_t(t);
    a.r[0] = r4;
    a.r[1] = 0x0u;
    a.r[2] = r6;
    a.r[3] = 0;
    a.s[0] = 0;
    r0 = tc_call(0x8c098c40u, &a);
    r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r12 = sh4_r(12); r13 = sh4_r(13); r14 = sh4_r(14);
    /* 8c08d9ca  tst r9,r0 */
    t = (r0 & r9) == 0;
    /* 8c08d9cc  bt 0x8c08d9e2 */
    if (t) goto L_8c08d9e2;
L_8c08d9ce:;
    /* 8c08d9ce  mov #1,r5 */
    r5 = 0x1u;
    /* 8c08d9d0  jsr @r10; 8c08d9d2  mov r14,r4 */
    r4 = r14;
    sh4_set_t(t);
    a.r[0] = r14;
    a.r[1] = 0x1u;
    a.r[2] = 0;
    a.r[3] = 0;
    a.s[0] = 0;
    r0 = tc_call(0x8c09774cu, &a);
    r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r13 = sh4_r(13); r14 = sh4_r(14);
    /* 8c08d9d4  mov.w @(0x8c08da54),r3 */
    /* 8c08d9d6  mov r0,r12 */
    r12 = r0;
    /* 8c08d9d8  add r14,r3 */
    r3 = 0xb8u + r14;
    /* 8c08d9da  mov.b @r3,r0 */
    /* 8c08d9dc  and #0xbf,r0 */
    r0 = (u32)(s32)(s8)rd8(r3) & 0xbfu;
    /* 8c08d9de  bra 0x8c08d9f4; 8c08d9e0  mov.b r0,@r3 */
    wr8(r3, (u8)r0);
    goto L_8c08d9f4;
L_8c08d9e2:;
    /* 8c08d9e2  mov.w @(0x8c08da54),r1 */
    /* 8c08d9e4  add r14,r1 */
    r1 = 0xb8u + r14;
    /* 8c08d9e6  mov.b @r1,r0 */
    /* 8c08d9e8  or #0x40,r0 */
    /* 8c08d9ea  mov.b r0,@r1 */
    wr8(r1, (u8)((u32)(s32)(s8)rd8(r1) | 0x40u));
    /* 8c08d9ec  mov.w @(0x8c08da58),r0 */
    /* 8c08d9ee  mov.l @(r0,r14),r3 */
    /* 8c08d9f0  add #1,r3 */
    /* 8c08d9f2  mov.l r3,@(r0,r14) */
    wr32(r14 + 0x90u, (rd32(r14 + 0x90u) + 1u));
L_8c08d9f4:;
    /* 8c08d9f4  mov.w @(0x8c08da5a),r0 */
    /* 8c08d9f6  mov.b @(r0,r14),r0 */
    /* 8c08d9f8  tst #0x10,r0 */
    t = ((u32)(s32)(s8)rd8(r14 + 0xbau) & 0x10u) == 0;
    /* 8c08d9fa  bf 0x8c08da06 */
    if (t) {
        /* 8c08d9fc  mov #116,r0 */
        /* 8c08d9fe  mov.l @(0x8c08da64),r3 */
        /* 8c08da00  mov.l @(r0,r14),r5 */
        r5 = rd32(r14 + 0x74u);
        /* 8c08da02  jsr @r3; 8c08da04  mov.l @r14,r4 */
        r4 = rd32(r14);
        sh4_set_r(12, r12); sh4_set_t(t);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = 0;
        a.r[3] = 0;
        a.s[0] = 0;
        r0 = tc_call(0x8c08ef34u, &a);
        r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r12 = sh4_r(12); r13 = sh4_r(13); r14 = sh4_r(14);
    }
    /* 8c08da06  cmp/pz r12 */
    t = (s32)r12 >= 0;
    /* 8c08da08  bt 0x8c08da0e */
    if (!t) {
        /* 8c08da0a  bra 0x8c08da80; 8c08da0c  mov r12,r0 */
        r0 = r12;
        goto L_8c08da80;
    }
    /* 8c08da0e  mov #116,r0 */
    /* 8c08da10  mov #-3,r3 */
    /* 8c08da12  mov.l r3,@(r0,r14) */
    wr32(r14 + 0x74u, 0xfffffffdu);
    /* 8c08da14  mov.w @(0x8c08da50),r0 */
    /* 8c08da16  mov.l @(r0,r14),r3 */
    /* 8c08da18  add #1,r3 */
    /* 8c08da1a  mov.l r3,@(r0,r14) */
    wr32(r14 + 0x1c0u, (rd32(r14 + 0x1c0u) + 1u));
    /* 8c08da1c  add #-12,r0 */
    /* 8c08da1e  mov.l @(r0,r14),r2 */
    /* 8c08da20  add #4,r0 */
    /* 8c08da22  mov.l @(r0,r14),r1 */
    /* 8c08da24  cmp/gt r2,r1 */
    /* 8c08da26  bf 0x8c08da68 */
    if ((s32)rd32(r14 + 0x1b8u) <= (s32)rd32(r14 + 0x1b4u)) goto L_8c08da68;
    /* 8c08da28  mov.w @(0x8c08da5c),r0 */
    /* 8c08da2a  mov.l @(r0,r14),r3 */
    r3 = rd32(r14 + 0x1b4u);
    /* 8c08da2c  add #4,r0 */
    /* 8c08da2e  mov.l @(r0,r14),r2 */
    r2 = rd32(r14 + 0x1b8u);
    /* 8c08da30  add #8,r0 */
    r0 = 0x1c0u;
    /* 8c08da32  mov.l @(r0,r14),r1 */
    r1 = rd32(r14 + 0x1c0u);
    /* 8c08da34  sub r3,r2 */
    r2 -= r3;
    /* 8c08da36  cmp/ge r1,r2 */
    t = (s32)r2 >= (s32)r1;
    /* 8c08da38  bt 0x8c08da68 */
    if (t) goto L_8c08da68;
L_8c08da3a:;
    /* 8c08da3a  mov r14,r4 */
    r4 = r14;
    /* 8c08da3c  add #4,r15 */
    r15 += 4u;
    /* 8c08da3e  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c08da40  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c08da42  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c08da44  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c08da46  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c08da48  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c08da4a  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    /* 8c08da4c  bra 0x8c08d588; 8c08da4e  mov.l @r15+,r14 */
    r14 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13); sh4_set_r(14, r14); sh4_set_t(t);
    a.r[0] = r4;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.s[0] = 0;
    r0 = tc_call(0x8c08d588u, &a);
    return (s32)r0;
L_8c08da68:;
    /* 8c08da68  mov.w @(0x8c08da94),r0 */
    /* 8c08da6a  mov.l @r13,r2 */
    /* 8c08da6c  mov.l @(r0,r14),r3 */
    /* 8c08da6e  cmp/hs r3,r2 */
    t = rd32(r13) >= rd32(r14 + 0x20cu);
    /* 8c08da70  bf 0x8c08da7e */
    if (t) {
        /* 8c08da72  mov.w @(0x8c08da96),r0 */
        /* 8c08da74  mov.b @(r0,r14),r0 */
        /* 8c08da76  tst #0x08,r0 */
        t = ((u32)(s32)(s8)rd8(r14 + 0xbbu) & 0x08u) == 0;
        /* 8c08da78  bf 0x8c08da7e */
        if (t) {
            /* 8c08da7a  bra 0x8c08d7da; 8c08da7c  nop */
            goto L_8c08d7da;
        }
    }
    /* 8c08da7e  mov.w @(0x8c08da98),r0 */
    r0 = 0x7d2u;
L_8c08da80:;
    /* 8c08da80  add #4,r15 */
    r15 += 4u;
    /* 8c08da82  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c08da84  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c08da86  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c08da88  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c08da8a  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c08da8c  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c08da8e  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    /* 8c08da90  rts; 8c08da92  mov.l @r15+,r14 */
    r14 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13); sh4_set_r(14, r14); sh4_set_t(t);
    return (s32)r0;
}
