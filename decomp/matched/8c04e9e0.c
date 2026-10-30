#include "tc_rt.h"

s32 fn_8c04e9e0(void)
{
    u32 r0 = 0, r13 = 0, r15 = 0, t = 0, ss = 0, sq = 0, sm = 0, pr = 0;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r13; (void)r15; (void)t; (void)ss; (void)sq; (void)sm; (void)pr;
    /* 8c04e9e0  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c04e9e2  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c04e9e4  mov.l @(0x8c04ea60),r3 */
    /* 8c04e9e6  jsr @r3; 8c04e9e8  nop */
    r0 = tc_call(0x8c0babaau, &a);
    /* 8c04e9ea  mov.l @(0x8c04ea64),r1 */
    /* 8c04e9ec  jsr @r1; 8c04e9ee  nop */
    r0 = tc_call(0x8c04d6cau, &a);
    /* 8c04e9f0  mov.l @(0x8c04ea68),r3 */
    /* 8c04e9f2  jsr @r3; 8c04e9f4  nop */
    r0 = tc_call(0x8c0b426eu, &a);
    /* 8c04e9f6  mov.l @(0x8c04ea6c),r1 */
    /* 8c04e9f8  jsr @r1; 8c04e9fa  nop */
    r0 = tc_call(0x8c0b37a8u, &a);
    /* 8c04e9fc  mov.l @(0x8c04ea70),r3 */
    /* 8c04e9fe  jsr @r3; 8c04ea00  nop */
    r0 = tc_call(0x8c0b3e6au, &a);
    /* 8c04ea02  mov.l @(0x8c04ea74),r1 */
    /* 8c04ea04  jsr @r1; 8c04ea06  nop */
    r0 = tc_call(0x8c0b487au, &a);
    t = sh4_t();
    /* 8c04ea08  stc sr,r0 */
    r0 = ((sh4_stc_sr() & 0xfffffcfcu) | (sm << 9) | (sq << 8) | (ss << 1) | t);
    /* 8c04ea0a  mov.w @(0x8c04ea5c),r3 */
    /* 8c04ea0c  and r3,r0 */
    r0 &= 0xffffff0fu;
    /* 8c04ea0e  or #0xf0,r0 */
    r0 |= 0xf0u;
    /* 8c04ea10  ldc r0,sr */
    sh4_ldc_sr(r0); t = r0 & 1u; ss = (r0 >> 1) & 1u; sq = (r0 >> 8) & 1u; sm = (r0 >> 9) & 1u;
    /* 8c04ea12  mov.l @(0x8c04ea78),r2 */
    /* 8c04ea14  mov.l @r2,r13 */
    r13 = rd32(0x8c0dfc54u);
    /* 8c04ea16  tst r13,r13 */
    t = r13 == 0;
    /* 8c04ea18  bt 0x8c04ea1e */
    if (!t) {
        /* 8c04ea1a  jsr @r13; 8c04ea1c  nop */
        sh4_set_r(13, r13); sh4_set_t(t);
        r0 = tc_call(r13, &a);
        r13 = sh4_r(13); t = sh4_t();
    }
    /* 8c04ea1e  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c04ea20  rts; 8c04ea22  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(13, r13); sh4_set_t(t);
    return (s32)r0;
}
