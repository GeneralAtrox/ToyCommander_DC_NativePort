#include "tc_rt.h"

void fn_8c01a9c8(s32 param_r4, s32 param_r5, f32 param_fr5, f32 param_fr6)
{
    u32 r0 = 0, r2 = 0, r3 = 0, r6 = 0, t = 0;
    f32 fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f;
    fr5 = param_fr5;
    fr6 = param_fr6;
    (void)r0; (void)r2; (void)r3; (void)r6; (void)t; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7;
    /* 8c01a9c8  mova @(0x8c01aad0),r0 */
    /* 8c01a9ca  mov.l @(52,r4),r6 */
    r6 = rd32((u32)param_r4 + 52u);
    /* 8c01a9cc  fmov.s @r0,fr3 */
    fr3 = rdf32(0x8c01aad0u);
    /* 8c01a9ce  mov.w @(0x8c01aaa8),r0 */
    /* 8c01a9d0  mov.l @(4,r6),r3 */
    r3 = rd32(r6 + 4u);
    /* 8c01a9d2  fmov.s @(r0,r4),fr4 */
    fr4 = rdf32((u32)param_r4 + 0xd8u);
    /* 8c01a9d4  mova @(0x8c01aad4),r0 */
    /* 8c01a9d6  fmov.s @r0,fr7 */
    fr7 = rdf32(0x8c01aad4u);
    /* 8c01a9d8  add r3,r6 */
    r6 += r3;
    /* 8c01a9da  mov.b @r6,r0 */
    /* 8c01a9dc  extu.b r0,r0 */
    r0 = (u32)(s32)(s8)rd8(r6) & 0xffu;
    /* 8c01a9de  cmp/eq #0,r0 */
    t = r0 == 0x0u;
    /* 8c01a9e0  bt/s 0x8c01a9ec; 8c01a9e2  fmul fr3,fr4 */
    fr4 = fr4 * fr3;
    if (t) {
        /* 8c01a9ec  mov #64,r0 */
        /* 8c01a9ee  add #4,r6 */
        r6 += 4u;
        /* 8c01a9f0  fmov.s @(r0,r6),fr5 */
        fr5 = rdf32(r6 + 0x40u);
        /* 8c01a9f2  mov #68,r0 */
        /* 8c01a9f4  fmov.s @(r0,r6),fr6 */
        fr6 = rdf32(r6 + 0x44u);
        /* 8c01a9f6  fmul fr7,fr5 */
        fr5 = fr5 * fr7;
        /* 8c01a9f8  bra 0x8c01aa06; 8c01a9fa  fmul fr7,fr6 */
        fr6 = fr6 * fr7;
    } else {
        /* 8c01a9e4  cmp/eq #1,r0 */
        /* 8c01a9e6  bt 0x8c01a9fc */
        if (r0 == 0x1u) {
            /* 8c01a9fc  mov #12,r0 */
            /* 8c01a9fe  add #4,r6 */
            r6 += 4u;
            /* 8c01aa00  fmov.s @(r0,r6),fr6 */
            /* 8c01aa02  fmul fr7,fr6 */
            fr6 = rdf32(r6 + 0xcu) * fr7;
            /* 8c01aa04  fmov fr6,fr5 */
            fr5 = fr6;
        } else {
            /* 8c01a9e8  bra 0x8c01aa06; 8c01a9ea  nop */
        }
    }
    /* 8c01aa06  fmov fr6,fr3 */
    /* 8c01aa08  fmul fr6,fr3 */
    /* 8c01aa0a  fmov fr5,fr0 */
    /* 8c01aa0c  mov.w @(0x8c01aaaa),r0 */
    /* 8c01aa0e  fmac fr0,fr5,fr3 */
    fr3 = sh4_fmac(fr5, fr5, (fr6 * fr6));
    /* 8c01aa10  fmov.s @(r0,r5),fr2 */
    fr2 = rdf32((u32)param_r5 + 0x2e8u);
    /* 8c01aa12  mov.w @(0x8c01aaac),r0 */
    r0 = 0x120u;
    /* 8c01aa14  fmul fr3,fr2 */
    /* 8c01aa16  fmul fr4,fr2 */
    fr2 = (fr2 * fr3) * fr4;
    /* 8c01aa18  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + (u32)param_r4, fr2);
    /* 8c01aa1a  mova @(0x8c01aad8),r0 */
    /* 8c01aa1c  fmov.s @r0,fr3 */
    fr3 = rdf32(0x8c01aad8u);
    /* 8c01aa1e  mov.w @(0x8c01aaae),r0 */
    r0 = 0x11cu;
    /* 8c01aa20  fmul fr3,fr4 */
    fr4 = fr4 * fr3;
    /* 8c01aa22  fmov.s fr4,@(r0,r4) */
    wrf32(r0 + (u32)param_r4, fr4);
    /* 8c01aa24  mov.w @(0x8c01aab0),r0 */
    /* 8c01aa26  fmov.s @(r0,r5),fr2 */
    fr2 = rdf32((u32)param_r5 + 0x2ecu);
    /* 8c01aa28  mov.w @(0x8c01aab2),r0 */
    r0 = 0x124u;
    /* 8c01aa2a  fmul fr4,fr2 */
    fr2 = fr2 * fr4;
    /* 8c01aa2c  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + (u32)param_r4, fr2);
    /* 8c01aa2e  mov.w @(0x8c01aab4),r0 */
    /* 8c01aa30  fmov.s @(r0,r5),fr2 */
    fr2 = rdf32((u32)param_r5 + 0x2f0u);
    /* 8c01aa32  mov.w @(0x8c01aab6),r0 */
    r0 = 0x128u;
    /* 8c01aa34  fmul fr4,fr2 */
    fr2 = fr2 * fr4;
    /* 8c01aa36  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + (u32)param_r4, fr2);
    /* 8c01aa38  mov.w @(0x8c01aab8),r0 */
    /* 8c01aa3a  fmov.s @(r0,r5),fr2 */
    fr2 = rdf32((u32)param_r5 + 0x2f4u);
    /* 8c01aa3c  mov.w @(0x8c01aaba),r0 */
    r0 = 0x12cu;
    /* 8c01aa3e  fmul fr4,fr2 */
    fr2 = fr2 * fr4;
    /* 8c01aa40  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + (u32)param_r4, fr2);
    /* 8c01aa42  mov.w @(0x8c01aabc),r0 */
    /* 8c01aa44  fmov.s @(r0,r5),fr2 */
    /* 8c01aa46  fmul fr4,fr2 */
    fr2 = rdf32((u32)param_r5 + 0x2f8u) * fr4;
    /* 8c01aa48  mov.w @(0x8c01aabe),r0 */
    r0 = 0x130u;
    /* 8c01aa4a  mov.l @(0x8c01aadc),r3 */
    /* 8c01aa4c  mov #0,r2 */
    r2 = 0x0u;
    /* 8c01aa4e  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + (u32)param_r4, fr2);
    /* 8c01aa50  add #-80,r0 */
    /* 8c01aa52  mov.l r3,@(r0,r4) */
    wr32((u32)param_r4 + 0xe0u, 0x8c01a9c2u);
    /* 8c01aa54  add #4,r0 */
    r0 = 0xe4u;
    /* 8c01aa56  rts; 8c01aa58  mov.l r2,@(r0,r4) */
    wr32(r0 + (u32)param_r4, r2);
    return;
}
