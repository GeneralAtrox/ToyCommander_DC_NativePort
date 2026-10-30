#include "tc_rt.h"

u32 fn_8c08d588(s32 param_1)
{
    u32 r0 = 0, r1 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r14 = 0, r15 = 0, t = 0, pr = 0, arg_s0 = 0;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_1;
    r5 = sh4_r(5);
    r6 = sh4_r(6);
    r7 = sh4_r(7);
    r14 = sh4_r(14);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r14; (void)r15; (void)t; (void)pr; (void)arg_s0;
    /* 8c08d588  mov.l r14,@-r15 */
    r15 -= 4u;
    wr32(r15, r14);
    /* 8c08d58a  mov #-1,r3 */
    /* 8c08d58c  mov #116,r0 */
    /* 8c08d58e  mov r4,r14 */
    r14 = r4;
    /* 8c08d590  mov.w @(0x8c08d612),r2 */
    /* 8c08d592  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c08d594  mov.l r3,@(r0,r14) */
    wr32(r4 + 0x74u, 0xffffffffu);
    /* 8c08d596  mov.w @(0x8c08d60c),r0 */
    /* 8c08d598  mov.l r2,@(r0,r14) */
    wr32(r4 + 0x1c4u, 0x7deu);
    /* 8c08d59a  mov.w @(0x8c08d614),r0 */
    /* 8c08d59c  mov.b @(r0,r14),r0 */
    r0 = (u32)(s32)(s8)rd8(r4 + 0xb9u);
    /* 8c08d59e  tst #0x04,r0 */
    t = (r0 & 0x04u) == 0;
    /* 8c08d5a0  bt 0x8c08d5ac */
    if (!t) {
        /* 8c08d5a2  lds.l @r15+,pr */
        pr = rd32(r15); r15 += 4u;
        /* 8c08d5a4  mov r14,r4 */
        r4 = r14;
        /* 8c08d5a6  mov #4,r5 */
        r5 = 0x4u;
        /* 8c08d5a8  bra 0x8c08d638; 8c08d5aa  mov.l @r15+,r14 */
        r14 = rd32(r15);
        r15 += 4u;
        sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(14, r14); sh4_set_t(t);
        a.r[0] = r4;
        a.r[1] = 0x4u;
        a.r[2] = r6;
        a.r[3] = r7;
        a.s[0] = 0;
        r0 = tc_call(0x8c08d638u, &a);
        return r0;
    }
    /* 8c08d5ac  mov.w @(0x8c08d616),r0 */
    /* 8c08d5ae  mov.b @(r0,r14),r0 */
    /* 8c08d5b0  tst #0x20,r0 */
    t = ((u32)(s32)(s8)rd8(r14 + 0xbau) & 0x20u) == 0;
    /* 8c08d5b2  bt 0x8c08d600 */
    if (!t) {
        /* 8c08d5b4  mov.w @(0x8c08d618),r0 */
        /* 8c08d5b6  mov.l @(r0,r14),r1 */
        /* 8c08d5b8  add #-8,r0 */
        /* 8c08d5ba  mov.l r1,@(r0,r14) */
        wr32(r14 + 0x1b4u, rd32(r14 + 0x1bcu));
        /* 8c08d5bc  mov.w @(0x8c08d616),r0 */
        /* 8c08d5be  mov.b @(r0,r14),r0 */
        /* 8c08d5c0  tst #0x10,r0 */
        t = ((u32)(s32)(s8)rd8(r14 + 0xbau) & 0x10u) == 0;
        /* 8c08d5c2  bt 0x8c08d5ea */
        if (!t) {
            /* 8c08d5c4  mov.w @(0x8c08d61a),r0 */
            /* 8c08d5c6  mov r14,r6 */
            /* 8c08d5c8  mov.w @(0x8c08d61c),r5 */
            /* 8c08d5ca  add #124,r6 */
            r6 = r14 + 124u;
            /* 8c08d5cc  mov.l @(r0,r14),r1 */
            r1 = rd32(r14 + 0x1b4u);
            /* 8c08d5ce  mov #0,r7 */
            r7 = 0x0u;
            /* 8c08d5d0  mov.l @(0x8c08d630),r3 */
            /* 8c08d5d2  add r14,r5 */
            r5 = 0x84u + r14;
            /* 8c08d5d4  mov.l r1,@-r15 */
            r15 -= 4u;
            wr32(r15, r1);
            /* 8c08d5d6  jsr @r3; 8c08d5d8  mov.l @(8,r14),r4 */
            r4 = rd32(r14 + 8u);
            sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(6, r6); sh4_set_r(7, r7); sh4_set_r(14, r14); sh4_set_t(t);
            arg_s0 = rd32(r15);
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = 0x0u;
            a.s[0] = arg_s0;
            r0 = tc_call(0x8c08edbcu, &a);
            r4 = sh4_r(4); r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7); r14 = sh4_r(14); t = sh4_t();
            /* 8c08d5da  add #4,r15 */
            r15 += 4u;
            /* 8c08d5dc  mov #116,r1 */
            /* 8c08d5de  mov.w @(0x8c08d61e),r3 */
            r3 = 0x7d2u;
            /* 8c08d5e0  add r14,r1 */
            /* 8c08d5e2  mov.l r0,@r1 */
            wr32((r14 + 0x74u), r0);
            /* 8c08d5e4  mov.w @(0x8c08d60c),r0 */
            r0 = 0x1c4u;
            /* 8c08d5e6  bra 0x8c08d5f0; 8c08d5e8  mov.l r3,@(r0,r14) */
            wr32(r0 + r14, r3);
        } else {
            /* 8c08d5ea  mov.w @(0x8c08d60c),r0 */
            /* 8c08d5ec  mov.w @(0x8c08d620),r1 */
            /* 8c08d5ee  mov.l r1,@(r0,r14) */
            wr32(r14 + 0x1c4u, 0x7d8u);
        }
        /* 8c08d5f0  mov.l @(0x8c08d634),r3 */
        /* 8c08d5f2  jsr @r3; 8c08d5f4  mov #0,r4 */
        r4 = 0x0u;
        sh4_set_r(4, r4); sh4_set_r(14, r14); sh4_set_t(t);
        a.r[0] = 0x0u;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.s[0] = 0;
        r0 = tc_call(0x8c08d3dcu, &a);
        r6 = sh4_r(6); r7 = sh4_r(7); r14 = sh4_r(14);
        /* 8c08d5f6  lds.l @r15+,pr */
        pr = rd32(r15); r15 += 4u;
        /* 8c08d5f8  mov r14,r4 */
        r4 = r14;
        /* 8c08d5fa  mov #0,r5 */
        r5 = 0x0u;
        /* 8c08d5fc  bra 0x8c08d638; 8c08d5fe  mov.l @r15+,r14 */
        r14 = rd32(r15);
        r15 += 4u;
        sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(14, r14);
        a.r[0] = r4;
        a.r[1] = 0x0u;
        a.r[2] = r6;
        a.r[3] = r7;
        a.s[0] = 0;
        r0 = tc_call(0x8c08d638u, &a);
        return r0;
    }
    /* 8c08d600  mov.w @(0x8c08d60c),r0 */
    /* 8c08d602  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c08d604  mov.l @(r0,r14),r0 */
    r0 = rd32(r14 + 0x1c4u);
    /* 8c08d606  rts; 8c08d608  mov.l @r15+,r14 */
    r14 = rd32(r15);
    r15 += 4u;
    sh4_set_r(14, r14); sh4_set_t(t);
    return r0;
}
