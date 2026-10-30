#include "tc_rt.h"

void fn_8c04e8ce(u32 param_1)
{
    u32 r0 = 0, r1 = 0, r4 = 0, r5 = 0, r15 = 0, t = 0, ss = 0, sq = 0, sm = 0, pr = 0;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_1;
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r4; (void)r5; (void)r15; (void)t; (void)ss; (void)sq; (void)sm; (void)pr;
    /* 8c04e8ce  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c04e8d0  add #-8,r15 */
    r15 -= 8u;
    /* 8c04e8d2  mov.l r4,@r15 */
    wr32(r15, r4);
    /* 8c04e8d4  mov.l @(0x8c04e98c),r3 */
    /* 8c04e8d6  mov.l @(0x8c04e988),r4 */
    /* 8c04e8d8  jsr @r3; 8c04e8da  nop */
    a.r[0] = 0x8c0f80bcu;
    a.r[1] = 0;
    a.r[2] = 0;
    a.rlo[0] = 0;
    a.rlo[1] = 0;
    r0 = tc_call(0x8c0bab98u, &a);
    /* 8c04e8dc  bsr 0x8c04e794; 8c04e8de  nop */
    a.r[0] = 0;
    a.r[1] = 0;
    a.r[2] = 0;
    a.rlo[0] = 0;
    a.rlo[1] = 0;
    r0 = tc_call(0x8c04e794u, &a);
    t = sh4_t();
    /* 8c04e8e0  stc sr,r0 */
    r0 = ((sh4_stc_sr() & 0xfffffcfcu) | (sm << 9) | (sq << 8) | (ss << 1) | t);
    /* 8c04e8e2  mov.w @(0x8c04e96a),r1 */
    /* 8c04e8e4  mov.l @(0x8c04e990),r3 */
    /* 8c04e8e6  mov.l @(0x8c04e994),r2 */
    /* 8c04e8e8  and r1,r0 */
    r0 &= 0xffffff0fu;
    /* 8c04e8ea  or #0xf0,r0 */
    r0 |= 0xf0u;
    /* 8c04e8ec  mov.l r3,@r2 */
    wr32(0x8c0dfc54u, 0x8c0bade0u);
    /* 8c04e8ee  ldc r0,sr */
    sh4_ldc_sr(r0); t = r0 & 1u; ss = (r0 >> 1) & 1u; sq = (r0 >> 8) & 1u; sm = (r0 >> 9) & 1u;
    /* 8c04e8f0  mov.l @(0x8c04e998),r3 */
    /* 8c04e8f2  jsr @r3; 8c04e8f4  nop */
    sh4_set_t(t);
    a.r[0] = 0;
    a.r[1] = 0;
    a.r[2] = 0;
    a.rlo[0] = 0;
    a.rlo[1] = 0;
    r0 = tc_call(0x8c0b4840u, &a);
    /* 8c04e8f6  mov.l @(0x8c04e9a0),r2 */
    /* 8c04e8f8  mov.l @(0x8c04e99c),r3 */
    /* 8c04e8fa  mov.l @r2,r5 */
    /* 8c04e8fc  mov.l @(0x8c04e9a8),r2 */
    /* 8c04e8fe  and r3,r5 */
    r5 = rd32(0x8c0c56c4u) & 0xe0000000u;
    /* 8c04e900  mov.l @(0x8c04e9a0),r3 */
    /* 8c04e902  mov.l @(0x8c04e9a4),r1 */
    /* 8c04e904  mov.l @r3,r0 */
    r0 = rd32(0x8c0c56c4u);
    /* 8c04e906  mov #-32,r3 */
    /* 8c04e908  or r1,r5 */
    r5 |= 0x0d000000u;
    /* 8c04e90a  or r2,r0 */
    r0 |= 0x80000000u;
    /* 8c04e90c  and r3,r0 */
    r0 &= 0xffffffe0u;
    /* 8c04e90e  mov.l @(0x8c04e9ac),r3 */
    /* 8c04e910  sub r0,r5 */
    r5 -= r0;
    /* 8c04e912  mov.l r0,@(4,r15) */
    wr32(r15 + 4u, r0);
    /* 8c04e914  mov r0,r4 */
    r4 = r0;
    /* 8c04e916  add #-32,r5 */
    r5 -= 32u;
    /* 8c04e918  jsr @r3; 8c04e91a  add #32,r4 */
    r4 += 32u;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = 0;
    a.rlo[0] = 0;
    a.rlo[1] = 0;
    r0 = tc_call(0x8c0b3e10u, &a);
    /* 8c04e91c  mov.l @(0x8c04e9b0),r2 */
    /* 8c04e91e  jsr @r2; 8c04e920  nop */
    a.r[0] = 0;
    a.r[1] = 0;
    a.r[2] = 0;
    a.rlo[0] = 0;
    a.rlo[1] = 0;
    r0 = tc_call(0x8c056bb8u, &a);
    /* 8c04e922  mov.l @(0x8c04e9b4),r3 */
    /* 8c04e924  jsr @r3; 8c04e926  nop */
    a.r[0] = 0;
    a.r[1] = 0;
    a.r[2] = 0;
    a.rlo[0] = 0;
    a.rlo[1] = 0;
    r0 = tc_call(0x8c0b486au, &a);
    /* 8c04e928  mov.l @(0x8c04e9c0),r2 */
    /* 8c04e92a  mov.l @(0x8c04e9bc),r5 */
    /* 8c04e92c  mov.l @(0x8c04e9b8),r6 */
    /* 8c04e92e  jsr @r2; 8c04e930  mov #0,r4 */
    r4 = 0x0u;
    a.r[0] = 0x0u;
    a.r[1] = 0x8c0e007cu;
    a.r[2] = 0x8c0ec09cu;
    a.rlo[0] = 0;
    a.rlo[1] = 0;
    r0 = tc_call(0x8c0b3288u, &a);
    /* 8c04e932  mov.l @(0x8c04e9c4),r3 */
    /* 8c04e934  jsr @r3; 8c04e936  nop */
    a.r[0] = 0;
    a.r[1] = 0;
    a.r[2] = 0;
    a.rlo[0] = 0;
    a.rlo[1] = 0;
    r0 = tc_call(0x8c0b4244u, &a);
    t = sh4_t();
    /* 8c04e938  stc sr,r0 */
    r0 = ((sh4_stc_sr() & 0xfffffcfcu) | (sm << 9) | (sq << 8) | (ss << 1) | t);
    /* 8c04e93a  mov.w @(0x8c04e96a),r2 */
    /* 8c04e93c  and r2,r0 */
    r0 &= 0xffffff0fu;
    /* 8c04e93e  ldc r0,sr */
    sh4_ldc_sr(r0); t = r0 & 1u; ss = (r0 >> 1) & 1u; sq = (r0 >> 8) & 1u; sm = (r0 >> 9) & 1u;
    /* 8c04e940  mov.l @(0x8c04e9c8),r3 */
    /* 8c04e942  jsr @r3; 8c04e944  nop */
    sh4_set_t(t);
    a.r[0] = 0;
    a.r[1] = 0;
    a.r[2] = 0;
    a.rlo[0] = 0;
    a.rlo[1] = 0;
    r0 = tc_call(0x8c04d59au, &a);
    /* 8c04e946  mov.l @(0x8c04e9cc),r3 */
    /* 8c04e948  mov #1,r1 */
    /* 8c04e94a  mov.l @(0x8c04e9d4),r2 */
    /* 8c04e94c  mov.l r1,@r3 */
    wr32(0x8c0dfc70u, 0x1u);
    /* 8c04e94e  mov.l @(0x8c04e9d0),r0 */
    r0 = 0x8c0dfc78u;
    /* 8c04e950  mov.l @r15,r1 */
    r1 = rd32(r15);
    /* 8c04e952  jsr @r2; 8c04e954  nop */
    a.r[0] = 0;
    a.r[1] = 0;
    a.r[2] = 0;
    a.rlo[0] = r0;
    a.rlo[1] = r1;
    r0 = tc_call(0x8c067e88u, &a);
    /* 8c04e956  mov.l @(0x8c04e9d8),r1 */
    /* 8c04e958  jsr @r1; 8c04e95a  nop */
    a.r[0] = 0;
    a.r[1] = 0;
    a.r[2] = 0;
    a.rlo[0] = 0;
    a.rlo[1] = 0;
    r0 = tc_call(0x8c04f2f2u, &a);
    /* 8c04e95c  mov.l @(0x8c04e9dc),r3 */
    /* 8c04e95e  jsr @r3; 8c04e960  nop */
    a.r[0] = 0;
    a.r[1] = 0;
    a.r[2] = 0;
    a.rlo[0] = 0;
    a.rlo[1] = 0;
    r0 = tc_call(0x8c04f2acu, &a);
    /* 8c04e962  add #8,r15 */
    r15 += 8u;
    /* 8c04e964  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c04e966  rts; 8c04e968  nop */
    return;
}
