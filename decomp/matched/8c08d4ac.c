#include "tc_rt.h"

s32 fn_8c08d4ac(s32 param_1)
{
    u32 r0 = 0, r2 = 0, r4 = 0, r5 = 0, r6 = 0, r14 = 0, r15 = 0, t = 0, pr = 0;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_1;
    r14 = sh4_r(14);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r4; (void)r5; (void)r6; (void)r14; (void)r15; (void)t; (void)pr;
    /* 8c08d4ac  mov.l r14,@-r15 */
    r15 -= 4u;
    wr32(r15, r14);
    /* 8c08d4ae  mov #2,r5 */
    r5 = 0x2u;
    /* 8c08d4b0  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c08d4b2  mov.l @(0x8c08d534),r3 */
    /* 8c08d4b4  mov r4,r14 */
    r14 = r4;
    /* 8c08d4b6  mov #1,r6 */
    r6 = 0x1u;
    /* 8c08d4b8  jsr @r3; 8c08d4ba  mov r6,r4 */
    r4 = r6;
    sh4_set_r(14, r14);
    a.r[0] = 0x1u;
    a.r[1] = 0x2u;
    a.r[2] = 0x1u;
    r0 = tc_call(0x8c098ea0u, &a);
    r14 = sh4_r(14);
    /* 8c08d4bc  mov.l @(52,r14),r2 */
    r2 = rd32(r14 + 52u);
    /* 8c08d4be  jsr @r2; 8c08d4c0  mov r14,r4 */
    r4 = r14;
    a.r[0] = r14;
    a.r[1] = r5;
    a.r[2] = r6;
    r0 = tc_call(r2, &a);
    r14 = sh4_r(14);
    /* 8c08d4c2  mov.l @(0x8c08d538),r3 */
    /* 8c08d4c4  jsr @r3; 8c08d4c6  mov r14,r4 */
    r4 = r14;
    a.r[0] = r14;
    a.r[1] = 0;
    a.r[2] = 0;
    r0 = tc_call(0x8c0977dcu, &a);
    r14 = sh4_r(14);
    /* 8c08d4c8  mov r0,r4 */
    r4 = r0;
    /* 8c08d4ca  cmp/pz r4 */
    t = (s32)r0 >= 0;
    /* 8c08d4cc  bt 0x8c08d4d8 */
    if (!t) {
        /* 8c08d4ce  mov r4,r0 */
        r0 = r4;
        /* 8c08d4d0  nop */
        /* 8c08d4d2  lds.l @r15+,pr */
        pr = rd32(r15); r15 += 4u;
        /* 8c08d4d4  rts; 8c08d4d6  mov.l @r15+,r14 */
        r14 = rd32(r15);
        r15 += 4u;
        sh4_set_r(14, r14); sh4_set_t(t);
        return (s32)r0;
    }
    /* 8c08d4d8  mov.w @(0x8c08d51e),r0 */
    /* 8c08d4da  mov #0,r3 */
    /* 8c08d4dc  mov.l r3,@(r0,r14) */
    wr32(r14 + 0x88u, 0x0u);
    /* 8c08d4de  add #4,r0 */
    /* 8c08d4e0  mov.l @(r0,r14),r2 */
    /* 8c08d4e2  tst r2,r2 */
    t = rd32(r14 + 0x8cu) == 0;
    /* 8c08d4e4  bt 0x8c08d506 */
    if (!t) {
        /* 8c08d4e6  mov.w @(0x8c08d520),r0 */
        /* 8c08d4e8  mov #0,r5 */
        /* 8c08d4ea  mov.l @(0x8c08d53c),r3 */
        /* 8c08d4ec  mov.l @(r0,r14),r4 */
        r4 = rd32(r14 + 0x8cu);
        /* 8c08d4ee  jsr @r3; 8c08d4f0  add #32,r4 */
        r4 += 32u;
        sh4_set_t(t);
        a.r[0] = r4;
        a.r[1] = 0;
        a.r[2] = 0;
        r0 = tc_call(0x8c04c164u, &a);
        r14 = sh4_r(14); t = sh4_t();
        /* 8c08d4f2  mov.w @(0x8c08d51e),r1 */
        /* 8c08d4f4  mov #-32,r2 */
        /* 8c08d4f6  add r14,r1 */
        /* 8c08d4f8  mov.l r0,@r1 */
        wr32((r14 + 0x88u), r0);
        /* 8c08d4fa  mov.w @(0x8c08d51e),r0 */
        /* 8c08d4fc  mov.l @(r0,r14),r3 */
        /* 8c08d4fe  mov.w @(0x8c08d522),r0 */
        /* 8c08d500  add #31,r3 */
        /* 8c08d502  and r2,r3 */
        /* 8c08d504  mov.l r3,@(r0,r14) */
        wr32(r14 + 0x210u, ((rd32(r14 + 0x88u) + 31u) & 0xffffffe0u));
    }
    /* 8c08d506  mov.w @(0x8c08d51a),r1 */
    /* 8c08d508  mov.w @(0x8c08d524),r0 */
    r0 = 0x7dbu;
    /* 8c08d50a  add r14,r1 */
    /* 8c08d50c  mov.l r0,@r1 */
    wr32((r14 + 0x1c4u), 0x7dbu);
    /* 8c08d50e  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c08d510  rts; 8c08d512  mov.l @r15+,r14 */
    r14 = rd32(r15);
    r15 += 4u;
    sh4_set_r(14, r14); sh4_set_t(t);
    return (s32)r0;
}
