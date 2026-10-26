#include "tc_rt.h"

void fn_8c01134c(u32 param_2, u32 param_3)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r6 = 0, r7 = 0, r13 = 0, r15 = 0, t = 0, pr = 0, fpul = 0;
    f32 fr0 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r6; (void)r7; (void)r13; (void)r15; (void)t; (void)pr; (void)fpul; (void)fr0; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6;
    /* 8c01134c  mov.l @(0x8c011478),r7 */
    r7 = 0x8c0fc3e4u;
    /* 8c01134e  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c011350  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c011352  mov.w @r7,r2 */
    r2 = (u32)(s32)(s16)rd16(0x8c0fc3e4u);
    /* 8c011354  mov.l @(0x8c01147c),r3 */
    r3 = 0x8c0a76c4u;
    /* 8c011356  tst r2,r2 */
    t = r2 == 0;
    /* 8c011358  bt/s 0x8c01136a; 8c01135a  mov.l @r3,r13 */
    r13 = rd32(r3);
    if (!t) {
        /* 8c01135c  mov.w @r7,r0 */
        /* 8c01135e  mov.l @(0x8c011480),r2 */
        /* 8c011360  extu.w r0,r0 */
        r0 = (u32)(s32)(s16)rd16(r7) & 0xffffu;
        /* 8c011362  jsr @r2; 8c011364  mov r13,r1 */
        r1 = r13;
        sh4_set_r(13, r13);
        a.rlo[0] = r0;
        a.rlo[1] = r13;
        r0 = tc_call(0x8c067d18u, &a);
        /* 8c011366  bra 0x8c011372; 8c011368  nop */
    } else {
        /* 8c01136a  mov.l @(0x8c011480),r2 */
        /* 8c01136c  mov.w @(0x8c01146e),r0 */
        r0 = 0x3e8u;
        /* 8c01136e  jsr @r2; 8c011370  mov r13,r1 */
        r1 = r13;
        sh4_set_r(13, r13);
        a.rlo[0] = r0;
        a.rlo[1] = r13;
        r0 = tc_call(0x8c067d18u, &a);
    }
    /* 8c011372  mov #15,r6 */
    /* 8c011374  fmov.s @r5,fr2 */
    fr2 = rdf32(param_3);
    /* 8c011376  mov #3,r3 */
    /* 8c011378  and r0,r6 */
    r6 = 0xfu & r0;
    /* 8c01137a  and r6,r3 */
    /* 8c01137c  lds r3,fpul */
    fpul = (0x3u & r6);
    /* 8c01137e  shar r6 */
    r6 = (u32)((s32)r6 >> 1);
    /* 8c011380  shar r6 */
    r6 = (u32)((s32)r6 >> 1);
    /* 8c011382  mova @(0x8c011484),r0 */
    /* 8c011384  float fpul,fr3 */
    fr3 = (f32)(s32)fpul;
    /* 8c011386  lds r6,fpul */
    fpul = r6;
    /* 8c011388  fmov.s @r0,fr4 */
    fr4 = rdf32(0x8c011484u);
    /* 8c01138a  mov #4,r0 */
    r0 = 0x4u;
    /* 8c01138c  fmov fr4,fr0 */
    fr0 = fr4;
    /* 8c01138e  fmov fr3,fr5 */
    fr5 = fr3;
    /* 8c011390  float fpul,fr3 */
    fr3 = (f32)(s32)fpul;
    /* 8c011392  fmul fr4,fr5 */
    fr5 = fr5 * fr4;
    /* 8c011394  fmov fr3,fr6 */
    /* 8c011396  fmul fr4,fr6 */
    fr6 = fr3 * fr4;
    /* 8c011398  fmac fr0,fr2,fr5 */
    fr5 = sh4_fmac(fr0, fr2, fr5);
    /* 8c01139a  fmov.s fr5,@r4 */
    wrf32(param_2, fr5);
    /* 8c01139c  fmov.s @(r0,r5),fr3 */
    /* 8c01139e  fmac fr0,fr3,fr6 */
    fr6 = sh4_fmac(fr0, rdf32(param_3 + 0x4u), fr6);
    /* 8c0113a0  fmov.s fr6,@(r0,r4) */
    wrf32(r0 + param_2, fr6);
    /* 8c0113a2  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c0113a4  rts; 8c0113a6  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(13, r13);
    return;
}
