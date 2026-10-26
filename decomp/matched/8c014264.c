#include "tc_rt.h"

void fn_8c014264(s32 param_r4, s32 param_r5, f32 param_fr5, f32 param_fr6)
{
    u32 r0 = 0, r2 = 0, r3 = 0, r6 = 0, t = 0;
    f32 fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f;
    fr5 = param_fr5;
    fr6 = param_fr6;
    (void)r0; (void)r2; (void)r3; (void)r6; (void)t; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7;
    /* 8c014264  mova @(0x8c014380),r0 */
    /* 8c014266  mov.l @(52,r4),r6 */
    r6 = rd32((u32)param_r4 + 52u);
    /* 8c014268  fmov.s @r0,fr3 */
    fr3 = rdf32(0x8c014380u);
    /* 8c01426a  mov.w @(0x8c014368),r0 */
    /* 8c01426c  mov.l @(4,r6),r3 */
    r3 = rd32(r6 + 4u);
    /* 8c01426e  fmov.s @(r0,r4),fr4 */
    fr4 = rdf32((u32)param_r4 + 0xd8u);
    /* 8c014270  mova @(0x8c014384),r0 */
    /* 8c014272  fmov.s @r0,fr7 */
    fr7 = rdf32(0x8c014384u);
    /* 8c014274  add r3,r6 */
    r6 += r3;
    /* 8c014276  mov.b @r6,r0 */
    /* 8c014278  extu.b r0,r0 */
    r0 = (u32)(s32)(s8)rd8(r6) & 0xffu;
    /* 8c01427a  cmp/eq #0,r0 */
    t = r0 == 0x0u;
    /* 8c01427c  bt/s 0x8c014288; 8c01427e  fmul fr3,fr4 */
    fr4 = fr4 * fr3;
    if (t) {
        /* 8c014288  mov #64,r0 */
        /* 8c01428a  add #4,r6 */
        r6 += 4u;
        /* 8c01428c  fmov.s @(r0,r6),fr6 */
        fr6 = rdf32(r6 + 0x40u);
        /* 8c01428e  mov #72,r0 */
        /* 8c014290  fmov.s @(r0,r6),fr5 */
        fr5 = rdf32(r6 + 0x48u);
        /* 8c014292  fmul fr7,fr6 */
        fr6 = fr6 * fr7;
        /* 8c014294  bra 0x8c0142a2; 8c014296  fmul fr7,fr5 */
        fr5 = fr5 * fr7;
    } else {
        /* 8c014280  cmp/eq #1,r0 */
        /* 8c014282  bt 0x8c014298 */
        if (r0 == 0x1u) {
            /* 8c014298  mov #12,r0 */
            /* 8c01429a  add #4,r6 */
            r6 += 4u;
            /* 8c01429c  fmov.s @(r0,r6),fr5 */
            /* 8c01429e  fmul fr7,fr5 */
            fr5 = rdf32(r6 + 0xcu) * fr7;
            /* 8c0142a0  fmov fr5,fr6 */
            fr6 = fr5;
        } else {
            /* 8c014284  bra 0x8c0142a2; 8c014286  nop */
        }
    }
    /* 8c0142a2  fmov fr5,fr3 */
    /* 8c0142a4  fmul fr5,fr3 */
    /* 8c0142a6  fmov fr6,fr0 */
    /* 8c0142a8  mov.w @(0x8c01436a),r0 */
    /* 8c0142aa  fmac fr0,fr6,fr3 */
    fr3 = sh4_fmac(fr6, fr6, (fr5 * fr5));
    /* 8c0142ac  fmov.s @(r0,r5),fr2 */
    /* 8c0142ae  mova @(0x8c014388),r0 */
    /* 8c0142b0  fmul fr3,fr2 */
    fr2 = rdf32((u32)param_r5 + 0x2c8u) * fr3;
    /* 8c0142b2  fmov.s @r0,fr3 */
    fr3 = rdf32(0x8c014388u);
    /* 8c0142b4  mov.w @(0x8c01436c),r0 */
    r0 = 0x124u;
    /* 8c0142b6  fmul fr4,fr2 */
    /* 8c0142b8  fmul fr3,fr2 */
    fr2 = (fr2 * fr4) * fr3;
    /* 8c0142ba  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + (u32)param_r4, fr2);
    /* 8c0142bc  mov.w @(0x8c01436e),r0 */
    /* 8c0142be  fmov.s @(r0,r5),fr2 */
    fr2 = rdf32((u32)param_r5 + 0x2c4u);
    /* 8c0142c0  mov.w @(0x8c014370),r0 */
    r0 = 0x11cu;
    /* 8c0142c2  fmul fr4,fr2 */
    fr2 = fr2 * fr4;
    /* 8c0142c4  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + (u32)param_r4, fr2);
    /* 8c0142c6  mov.w @(0x8c01436e),r0 */
    /* 8c0142c8  fmov.s @(r0,r5),fr2 */
    fr2 = rdf32((u32)param_r5 + 0x2c4u);
    /* 8c0142ca  add #8,r0 */
    /* 8c0142cc  fmov.s @(r0,r5),fr1 */
    fr1 = rdf32((u32)param_r5 + 0x2ccu);
    /* 8c0142ce  mov.w @(0x8c014372),r0 */
    r0 = 0x128u;
    /* 8c0142d0  fmul fr2,fr1 */
    /* 8c0142d2  fmul fr4,fr1 */
    fr1 = (fr1 * fr2) * fr4;
    /* 8c0142d4  fmov.s fr1,@(r0,r4) */
    wrf32(r0 + (u32)param_r4, fr1);
    /* 8c0142d6  mov.w @(0x8c01436e),r0 */
    /* 8c0142d8  fmov.s @(r0,r5),fr2 */
    /* 8c0142da  add #12,r0 */
    /* 8c0142dc  fmov.s @(r0,r5),fr1 */
    /* 8c0142de  fmul fr2,fr1 */
    /* 8c0142e0  fmul fr4,fr1 */
    fr1 = (rdf32((u32)param_r5 + 0x2d0u) * rdf32((u32)param_r5 + 0x2c4u)) * fr4;
    /* 8c0142e2  mov.w @(0x8c014374),r0 */
    r0 = 0x12cu;
    /* 8c0142e4  mov #0,r2 */
    r2 = 0x0u;
    /* 8c0142e6  mov.l @(0x8c01438c),r3 */
    /* 8c0142e8  fmov.s fr1,@(r0,r4) */
    wrf32(r0 + (u32)param_r4, fr1);
    /* 8c0142ea  mov.w @(0x8c01436e),r0 */
    /* 8c0142ec  fmov.s @(r0,r5),fr2 */
    fr2 = rdf32((u32)param_r5 + 0x2c4u);
    /* 8c0142ee  add #16,r0 */
    /* 8c0142f0  fmov.s @(r0,r5),fr1 */
    fr1 = rdf32((u32)param_r5 + 0x2d4u);
    /* 8c0142f2  mov.w @(0x8c014376),r0 */
    r0 = 0x130u;
    /* 8c0142f4  fmul fr2,fr1 */
    /* 8c0142f6  fmul fr4,fr1 */
    fr1 = (fr1 * fr2) * fr4;
    /* 8c0142f8  fmov.s fr1,@(r0,r4) */
    wrf32(r0 + (u32)param_r4, fr1);
    /* 8c0142fa  mov.w @(0x8c014378),r0 */
    /* 8c0142fc  fmov.s @(r0,r5),fr2 */
    fr2 = rdf32((u32)param_r5 + 0x2d8u);
    /* 8c0142fe  mov.w @(0x8c01437a),r0 */
    r0 = 0x134u;
    /* 8c014300  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + (u32)param_r4, fr2);
    /* 8c014302  add #-84,r0 */
    /* 8c014304  mov.l r3,@(r0,r4) */
    wr32((u32)param_r4 + 0xe0u, 0x8c01421eu);
    /* 8c014306  add #4,r0 */
    r0 = 0xe4u;
    /* 8c014308  rts; 8c01430a  mov.l r2,@(r0,r4) */
    wr32(r0 + (u32)param_r4, r2);
    return;
}
