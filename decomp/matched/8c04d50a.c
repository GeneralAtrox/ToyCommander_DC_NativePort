#include "tc_rt.h"

/* The function's body, which calls itself: sp and ret_addr are r15 and PR on entry. */
static void body(u32 sp, u32 ret_addr, u32 param_1)
{
    u32 r0 = 0, r4 = 0, r13 = 0, r15 = 0, t = 0, pr = 0;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_1;
    r13 = sh4_r(13);
    r15 = sp;
    pr = ret_addr;
    (void)r0; (void)r4; (void)r13; (void)r15; (void)t; (void)pr;
    /* 8c04d50a  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c04d50c  mov r4,r13 */
    r13 = r4;
    /* 8c04d50e  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c04d510  tst r13,r13 */
    t = r4 == 0;
    /* 8c04d512  bt 0x8c04d530 */
    if (!t) {
        /* 8c04d514  bsr 0x8c04d50a; 8c04d516  mov.l @r13,r4 */
        r4 = rd32(r13);
        sh4_set_r(13, r13); sh4_set_t(t);
        body(r15, 0x8c04d518u, r4);
        r13 = sh4_r(13);
        /* 8c04d518  mov.w @(0x8c04d552),r0 */
        r0 = 0x108u;
        /* 8c04d51a  mov.l @(r0,r13),r3 */
        /* 8c04d51c  tst r3,r3 */
        t = rd32(r13 + 0x108u) == 0;
        /* 8c04d51e  bt 0x8c04d526 */
        if (!t) {
            /* 8c04d520  mov.l @(0x8c04d560),r3 */
            /* 8c04d522  jsr @r3; 8c04d524  mov.l @(r0,r13),r4 */
            r4 = rd32(r0 + r13);
            sh4_set_t(t);
            a.r[0] = r4;
            r0 = tc_call(0x8c04f102u, &a);
            r13 = sh4_r(13); t = sh4_t();
        }
        /* 8c04d526  lds.l @r15+,pr */
        pr = rd32(r15); r15 += 4u;
        /* 8c04d528  mov.l @(0x8c04d560),r2 */
        /* 8c04d52a  mov r13,r4 */
        r4 = r13;
        /* 8c04d52c  jmp @r2; 8c04d52e  mov.l @r15+,r13 */
        r13 = rd32(r15);
        r15 += 4u;
        sh4_set_r(13, r13); sh4_set_t(t);
        a.r[0] = r4;
        r0 = tc_call(0x8c04f102u, &a);
        return;
    }
    /* 8c04d530  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c04d532  rts; 8c04d534  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(13, r13); sh4_set_t(t);
    return;
}

void fn_8c04d50a(u32 param_1)
{
    body(0x8cffe000u, 0x8cfff000u, param_1);
}
