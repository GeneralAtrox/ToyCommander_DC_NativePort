#include "tc_rt.h"

u32 fn_8c04aefa(u32 param_1, u32 param_2, u32 param_3, u32 param_4)
{
    u32 r0 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, macl = 0, pr = 0, fl_ = 0;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_1;
    r5 = (u32)param_2;
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r3; (void)r4; (void)r5; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)macl; (void)pr; (void)fl_;
    /* 8c04aefa  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c04aefc  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c04aefe  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c04af00  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c04af02  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c04af04  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c04af06  add #-8,r15 */
    r15 -= 8u;
    /* 8c04af08  mov r4,r12 */
    r12 = r4;
    /* 8c04af0a  mov.w @(0x8c04afce),r9 */
    r9 = 0x8cu;
    /* 8c04af0c  mov.l r5,@(4,r15) */
    wr32(r15 + 4u, r5);
    /* 8c04af0e  mov r7,r10 */
    r10 = param_4;
    /* 8c04af10  mov.l r6,@r15 */
    wr32(r15, param_3);
    /* 8c04af12  mov.l @r12,r3 */
    /* 8c04af14  cmp/pl r3 */
    t = (s32)rd32(r4) > 0;
    /* 8c04af16  bf/s 0x8c04af4c; 8c04af18  mov #0,r13 */
    r13 = 0x0u;
    do {
        if (t) {
            for (;;) {
                /* 8c04af1a  mul.l r9,r13 */
                macl = r13 * r9;
                /* 8c04af1c  mov.l @(8,r12),r3 */
                r3 = rd32(r12 + 8u);
                /* 8c04af1e  mov.l @(4,r15),r2 */
                r2 = rd32(r15 + 4u);
                /* 8c04af20  mov.l @r15,r5 */
                r5 = rd32(r15);
                /* 8c04af22  sts macl,r4 */
                /* 8c04af24  add r3,r4 */
                r4 = macl + r3;
                /* 8c04af26  mov r4,r11 */
                /* 8c04af28  add #4,r11 */
                r11 = r4 + 4u;
                /* 8c04af2a  jsr @r2; 8c04af2c  mov.l @r11,r4 */
                r4 = rd32(r11);
                sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = param_3;
                a.r[3] = param_4;
                r0 = tc_call(r2, &a);
                r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                /* 8c04af2e  mov r0,r3 */
                /* 8c04af30  tst r3,r3 */
                t = r0 == 0;
                /* 8c04af32  bf/s 0x8c04af44; 8c04af34  mov.l r0,@r11 */
                wr32(r11, r0);
                if (t) {
                    /* 8c04af36  tst r10,r10 */
                    /* 8c04af38  bt 0x8c04af40 */
                    if (r10 != 0) {
                        /* 8c04af3a  mov r12,r5 */
                        /* 8c04af3c  jsr @r10; 8c04af3e  mov r13,r4 */
                        r4 = r13;
                        a.r[0] = r13;
                        a.r[1] = r12;
                        a.r[2] = 0;
                        a.r[3] = 0;
                        r0 = tc_call(r10, &a);
                    }
                    /* 8c04af40  bra 0x8c04af52; 8c04af42  mov #0,r0 */
                    r0 = 0x0u;
                    fl_ = 1u;
                    break;
                }
                /* 8c04af44  mov.l @r12,r2 */
                r2 = rd32(r12);
                /* 8c04af46  add #1,r13 */
                r13 += 1u;
                /* 8c04af48  cmp/ge r2,r13 */
                /* 8c04af4a  bf 0x8c04af1a */
                if ((s32)r13 >= (s32)r2) {
                    fl_ = 2u;
                    break;
                }
            }
            if (fl_ == 2u) {
                fl_ = 0u;
            } else if (fl_ == 1u) {
                fl_ = 0u;
                break;
            }
        }
        /* 8c04af4c  bsr 0x8c04af62; 8c04af4e  mov r12,r4 */
        r4 = r12;
        sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(12, r12); sh4_set_r(13, r13);
        a.r[0] = r12;
        a.r[1] = 0;
        a.r[2] = 0;
        a.r[3] = 0;
        r0 = tc_call(0x8c04af62u, &a);
        /* 8c04af50  mov #1,r0 */
        r0 = 0x1u;
    } while (0);
    /* 8c04af52  add #8,r15 */
    r15 += 8u;
    /* 8c04af54  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c04af56  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c04af58  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c04af5a  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c04af5c  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c04af5e  rts; 8c04af60  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return r0;
}
