#include "tc_rt.h"

u32 fn_8c041cfe(u32 param_2, s32 param_3, u32 param_r4)
{
    u32 r0 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r15 = 0, pr = 0, arg_s0 = 0;
    f32 fr3 = 0.0f, fr4 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r5 = (u32)param_2;
    r6 = (u32)param_3;
    r7 = sh4_r(7);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r4; (void)r5; (void)r6; (void)r7; (void)r15; (void)pr; (void)arg_s0; (void)fr3; (void)fr4;
    /* 8c041cfe  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c041d00  add #-12,r15 */
    r15 -= 12u;
    /* 8c041d02  mov.l @(0x8c041dc0),r2 */
    /* 8c041d04  mov.l r5,@(4,r15) */
    wr32(r15 + 4u, r5);
    /* 8c041d06  mov.l r6,@r15 */
    wr32(r15, r6);
    /* 8c041d08  mov.l @r2,r3 */
    /* 8c041d0a  tst r3,r3 */
    /* 8c041d0c  bt 0x8c041d16 */
    if (rd32(0x8c0a7304u) == 0) {
        /* 8c041d16  mov.l @r15,r3 */
        /* 8c041d18  tst r3,r3 */
        /* 8c041d1a  bt 0x8c041d28 */
        if (rd32(r15) == 0) {
            /* 8c041d28  mov #0,r4 */
            r4 = 0x0u;
        } else {
            /* 8c041d1c  bsr 0x8c041cd8; 8c041d1e  nop */
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            a.fr[0] = 0;
            a.s[0] = 0;
            r0 = tc_call(0x8c041cd8u, &a);
            r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7);
            /* 8c041d20  tst r0,r0 */
            /* 8c041d22  bt 0x8c041d28 */
            if (r0 == 0) {
                /* 8c041d28  mov #0,r4 */
                r4 = 0x0u;
            } else {
                /* 8c041d24  bra 0x8c041d2a; 8c041d26  mov.l @r15,r4 */
                r4 = rd32(r15);
            }
        }
        /* 8c041d2a  mov.l @(0x8c041dc4),r3 */
        /* 8c041d2c  mov #8,r0 */
        r0 = 0x8u;
        /* 8c041d2e  fldi0 fr3 */
        fr3 = 0.0f;
        /* 8c041d30  fmov.s fr3,@(r0,r15) */
        wrf32(r0 + r15, fr3);
        /* 8c041d32  mov.l r4,@r15 */
        wr32(r15, r4);
        /* 8c041d34  jsr @r3; 8c041d36  mov.l @(4,r15),r4 */
        r4 = rd32(r15 + 4u);
        sh4_set_r(4, r4);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = 0;
        a.s[0] = 0;
        r0 = tc_call(0x8c040ff2u, &a);
        r5 = sh4_r(5);
        /* 8c041d38  mov #1,r2 */
        /* 8c041d3a  mov r0,r4 */
        r4 = r0;
        /* 8c041d3c  mov #12,r0 */
        /* 8c041d3e  mov.l r2,@-r15 */
        r15 -= 4u;
        wr32(r15, 0x1u);
        /* 8c041d40  fmov.s @(r0,r15),fr4 */
        fr4 = rdf32(r15 + 0xcu);
        /* 8c041d42  mov #0,r7 */
        r7 = 0x0u;
        /* 8c041d44  mov.l @(0x8c041dc8),r3 */
        /* 8c041d46  mov r7,r6 */
        r6 = 0x0u;
        /* 8c041d48  jsr @r3; 8c041d4a  mov.l @(4,r15),r5 */
        r5 = rd32(r15 + 4u);
        sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(6, r6); sh4_set_r(7, r7);
        arg_s0 = rd32(r15);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = 0x0u;
        a.r[3] = 0x0u;
        a.fr[0] = fr4;
        a.s[0] = arg_s0;
        r0 = tc_call(0x8c04ba3au, &a);
        /* 8c041d4c  add #4,r15 */
        r15 += 4u;
        /* 8c041d4e  mov r0,r5 */
        r5 = r0;
        /* 8c041d50  add #12,r15 */
        r15 += 12u;
        /* 8c041d52  lds.l @r15+,pr */
        pr = rd32(r15); r15 += 4u;
        /* 8c041d54  rts; 8c041d56  nop */
        sh4_set_r(5, r5);
        return r0;
    }
    /* 8c041d0e  add #12,r15 */
    r15 += 12u;
    /* 8c041d10  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c041d12  rts; 8c041d14  mov #0,r0 */
    r0 = 0x0u;
    return r0;
}
