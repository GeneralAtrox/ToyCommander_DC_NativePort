#include "tc_rt.h"

u32 fn_8c01cae6(u32 param_1, u32 param_2, u32 param_3)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, pr = 0;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_1;
    r5 = (u32)param_2;
    r6 = (u32)param_3;
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)pr;
    /* 8c01cae6  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c01cae8  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c01caea  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c01caec  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c01caee  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c01caf0  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c01caf2  add #-8,r15 */
    r15 -= 8u;
    /* 8c01caf4  mov.l r5,@(4,r15) */
    wr32(r15 + 4u, r5);
    /* 8c01caf6  mov r4,r13 */
    r13 = r4;
    /* 8c01caf8  mov.l r6,@r15 */
    wr32(r15, r6);
    for (;;) {
        /* 8c01cafa  mov r13,r4 */
        /* 8c01cafc  mov.l @r4,r2 */
        r2 = rd32(r13);
        /* 8c01cafe  mov #-2,r5 */
        r5 = 0xfffffffeu;
        /* 8c01cb00  mov.w @(0x8c01cb88),r6 */
        r6 = 0xa2u;
        /* 8c01cb02  add #1,r2 */
        r2 += 1u;
        /* 8c01cb04  mov r2,r12 */
        /* 8c01cb06  and r5,r12 */
        r12 = r2 & 0xfffffffeu;
        /* 8c01cb08  mov.l r12,@r4 */
        wr32(r13, r12);
        /* 8c01cb0a  mov.l @r4,r3 */
        r3 = rd32(r13);
        /* 8c01cb0c  mov.w @r12,r12 */
        r12 = (u32)(s32)(s16)rd16(r12);
        /* 8c01cb0e  add #2,r3 */
        r3 += 2u;
        /* 8c01cb10  mov.l r3,@r4 */
        wr32(r13, r3);
        /* 8c01cb12  exts.w r12,r4 */
        /* 8c01cb14  cmp/eq r6,r4 */
        /* 8c01cb16  bf 0x8c01cb6e */
        if (((u32)(s32)(s16)r12) != 0xa2u) {
            /* 8c01cb6e  mov.l @r13,r1 */
            r1 = rd32(r13);
            /* 8c01cb70  mov #0,r0 */
            r0 = 0x0u;
            /* 8c01cb72  add #-2,r1 */
            r1 -= 2u;
            /* 8c01cb74  mov.l r1,@r13 */
            wr32(r13, r1);
            break;
        }
        /* 8c01cb18  mov.l @r13,r2 */
        r2 = rd32(r13);
        /* 8c01cb1a  mov #-4,r4 */
        /* 8c01cb1c  mov.l @(0x8c01cb90),r9 */
        r9 = 0x8c0a57a4u;
        /* 8c01cb1e  add #3,r2 */
        r2 += 3u;
        /* 8c01cb20  mov.w @(0x8c01cb8a),r10 */
        r10 = 0xffffff51u;
        /* 8c01cb22  mov r2,r12 */
        /* 8c01cb24  and r4,r12 */
        r12 = r2 & 0xfffffffcu;
        /* 8c01cb26  mov r13,r4 */
        /* 8c01cb28  mov r12,r3 */
        /* 8c01cb2a  add #4,r3 */
        /* 8c01cb2c  mov.l r3,@r13 */
        wr32(r13, (r12 + 4u));
        /* 8c01cb2e  mov.l @r4,r2 */
        /* 8c01cb30  add #1,r2 */
        /* 8c01cb32  mov r2,r11 */
        /* 8c01cb34  and r5,r11 */
        r11 = (rd32(r13) + 1u) & r5;
        /* 8c01cb36  mov.l r11,@r4 */
        wr32(r13, r11);
        /* 8c01cb38  mov.l @r4,r3 */
        r3 = rd32(r13);
        /* 8c01cb3a  mov.w @r11,r11 */
        r11 = (u32)(s32)(s16)rd16(r11);
        /* 8c01cb3c  add #2,r3 */
        r3 += 2u;
        /* 8c01cb3e  mov.l r3,@r4 */
        wr32(r13, r3);
        /* 8c01cb40  exts.w r11,r11 */
        r11 = (u32)(s32)(s16)r11;
        /* 8c01cb42  mov r11,r0 */
        /* 8c01cb44  nop */
        /* 8c01cb46  add r10,r0 */
        /* 8c01cb48  shll2 r0 */
        /* 8c01cb4a  mov.l @(r0,r9),r3 */
        r3 = rd32(((r11 + 0xffffff51u) << 2) + 0x8c0a57a4u);
        /* 8c01cb4c  jsr @r3; 8c01cb4e  mov.l @(4,r15),r5 */
        r5 = rd32(r15 + 4u);
        sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
        a.r[0] = r13;
        a.r[1] = r5;
        a.r[2] = r6;
        r0 = tc_call(r3, &a);
        r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c01cb50  mov r0,r4 */
        r4 = r0;
        /* 8c01cb52  tst r4,r4 */
        /* 8c01cb54  bt 0x8c01cb66 */
        if (r0 == 0) {
            /* 8c01cb66  mov.l @r12,r2 */
            /* 8c01cb68  add r12,r2 */
            r2 = rd32(r12) + r12;
            /* 8c01cb6a  bra 0x8c01cafa; 8c01cb6c  mov.l r2,@r13 */
            wr32(r13, r2);
        } else {
            /* 8c01cb56  mov.l @(0x8c01cb94),r3 */
            /* 8c01cb58  mov.l @r15,r5 */
            r5 = rd32(r15);
            /* 8c01cb5a  jsr @r3; 8c01cb5c  mov.l @r13,r4 */
            r4 = rd32(r13);
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = 0;
            r0 = tc_call(0x8c01e97cu, &a);
            r13 = sh4_r(13);
            /* 8c01cb5e  cmp/eq #1,r0 */
            /* 8c01cb60  bf 0x8c01cafa */
            if (r0 == 0x1u) {
                /* 8c01cb62  bra 0x8c01cb76; 8c01cb64  mov #1,r0 */
                r0 = 0x1u;
                break;
            }
        }
    }
    /* 8c01cb76  add #8,r15 */
    r15 += 8u;
    /* 8c01cb78  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c01cb7a  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c01cb7c  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c01cb7e  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c01cb80  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c01cb82  rts; 8c01cb84  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return r0;
}
