#include "tc_rt.h"

void fn_8c03c864(s32 param_r4, s32 param_r5, f32 param_fr6, f32 param_fr7, f32 param_fr8)
{
    u32 r0 = 0, r2 = 0, r3 = 0, r6 = 0, t = 0;
    f32 fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f;
    fr6 = param_fr6;
    fr7 = param_fr7;
    fr8 = param_fr8;
    (void)r0; (void)r2; (void)r3; (void)r6; (void)t; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8;
    /* 8c03c864  mova @(0x8c03c998),r0 */
    /* 8c03c866  mov.l @(52,r4),r6 */
    r6 = rd32((u32)param_r4 + 52u);
    /* 8c03c868  fmov.s @r0,fr3 */
    fr3 = rdf32(0x8c03c998u);
    /* 8c03c86a  mov.w @(0x8c03c97a),r0 */
    /* 8c03c86c  mov.l @(4,r6),r3 */
    r3 = rd32(r6 + 4u);
    /* 8c03c86e  fmov.s @(r0,r4),fr4 */
    fr4 = rdf32((u32)param_r4 + 0xd8u);
    /* 8c03c870  mova @(0x8c03c99c),r0 */
    /* 8c03c872  fmov.s @r0,fr5 */
    fr5 = rdf32(0x8c03c99cu);
    /* 8c03c874  add r3,r6 */
    r6 += r3;
    /* 8c03c876  mov.b @r6,r0 */
    /* 8c03c878  extu.b r0,r0 */
    r0 = (u32)(s32)(s8)rd8(r6) & 0xffu;
    /* 8c03c87a  cmp/eq #0,r0 */
    t = r0 == 0x0u;
    /* 8c03c87c  bt/s 0x8c03c888; 8c03c87e  fmul fr3,fr4 */
    fr4 = fr4 * fr3;
    if (t) {
        /* 8c03c888  mov #64,r0 */
        /* 8c03c88a  add #4,r6 */
        r6 += 4u;
        /* 8c03c88c  fmov.s @(r0,r6),fr8 */
        fr8 = rdf32(r6 + 0x40u);
        /* 8c03c88e  mov #68,r0 */
        /* 8c03c890  fmov.s @(r0,r6),fr7 */
        fr7 = rdf32(r6 + 0x44u);
        /* 8c03c892  mov #72,r0 */
        /* 8c03c894  fmul fr5,fr8 */
        fr8 = fr8 * fr5;
        /* 8c03c896  fmov.s @(r0,r6),fr6 */
        fr6 = rdf32(r6 + 0x48u);
        /* 8c03c898  fmul fr5,fr7 */
        fr7 = fr7 * fr5;
        /* 8c03c89a  bra 0x8c03c8aa; 8c03c89c  fmul fr5,fr6 */
        fr6 = fr6 * fr5;
    } else {
        /* 8c03c880  cmp/eq #1,r0 */
        /* 8c03c882  bt 0x8c03c89e */
        if (r0 == 0x1u) {
            /* 8c03c89e  mov #12,r0 */
            /* 8c03c8a0  add #4,r6 */
            r6 += 4u;
            /* 8c03c8a2  fmov.s @(r0,r6),fr6 */
            /* 8c03c8a4  fmul fr5,fr6 */
            fr6 = rdf32(r6 + 0xcu) * fr5;
            /* 8c03c8a6  fmov fr6,fr8 */
            fr8 = fr6;
            /* 8c03c8a8  fmov fr6,fr7 */
            fr7 = fr6;
        } else {
            /* 8c03c884  bra 0x8c03c8aa; 8c03c886  nop */
        }
    }
    /* 8c03c8aa  fmov fr8,fr5 */
    /* 8c03c8ac  fmul fr8,fr5 */
    fr5 = fr8 * fr8;
    /* 8c03c8ae  fmov fr7,fr0 */
    /* 8c03c8b0  mov.w @(0x8c03c97c),r0 */
    /* 8c03c8b2  fmov fr5,fr3 */
    /* 8c03c8b4  fmac fr0,fr7,fr3 */
    fr3 = sh4_fmac(fr7, fr7, fr5);
    /* 8c03c8b6  fmov.s @(r0,r5),fr2 */
    fr2 = rdf32((u32)param_r5 + 0x2d4u);
    /* 8c03c8b8  mov.w @(0x8c03c97e),r0 */
    r0 = 0x128u;
    /* 8c03c8ba  fmov fr6,fr0 */
    /* 8c03c8bc  fmac fr0,fr6,fr5 */
    fr5 = sh4_fmac(fr6, fr6, fr5);
    /* 8c03c8be  fmul fr3,fr2 */
    /* 8c03c8c0  fmul fr4,fr2 */
    fr2 = (fr2 * fr3) * fr4;
    /* 8c03c8c2  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + (u32)param_r4, fr2);
    /* 8c03c8c4  mov.w @(0x8c03c980),r0 */
    /* 8c03c8c6  fmov.s @(r0,r5),fr3 */
    fr3 = rdf32((u32)param_r5 + 0x2d8u);
    /* 8c03c8c8  mov.w @(0x8c03c982),r0 */
    r0 = 0x12cu;
    /* 8c03c8ca  fmul fr5,fr3 */
    /* 8c03c8cc  fmul fr4,fr3 */
    fr3 = (fr3 * fr5) * fr4;
    /* 8c03c8ce  fmov.s fr3,@(r0,r4) */
    wrf32(r0 + (u32)param_r4, fr3);
    /* 8c03c8d0  mova @(0x8c03c9a0),r0 */
    /* 8c03c8d2  fmov.s @r0,fr5 */
    fr5 = rdf32(0x8c03c9a0u);
    /* 8c03c8d4  fmov fr4,fr3 */
    /* 8c03c8d6  fmul fr5,fr3 */
    fr3 = fr4 * fr5;
    /* 8c03c8d8  mov.w @(0x8c03c984),r0 */
    r0 = 0x124u;
    /* 8c03c8da  fmov.s fr3,@(r0,r4) */
    wrf32(r0 + (u32)param_r4, fr3);
    /* 8c03c8dc  mov.w @(0x8c03c986),r0 */
    /* 8c03c8de  fmov.s @(r0,r5),fr3 */
    fr3 = rdf32((u32)param_r5 + 0x2dcu);
    /* 8c03c8e0  mov.w @(0x8c03c988),r0 */
    r0 = 0x130u;
    /* 8c03c8e2  fmul fr4,fr3 */
    /* 8c03c8e4  fmul fr5,fr3 */
    fr3 = (fr3 * fr4) * fr5;
    /* 8c03c8e6  fmov.s fr3,@(r0,r4) */
    wrf32(r0 + (u32)param_r4, fr3);
    /* 8c03c8e8  mov.w @(0x8c03c98a),r0 */
    /* 8c03c8ea  fmov.s @(r0,r5),fr3 */
    fr3 = rdf32((u32)param_r5 + 0x2e0u);
    /* 8c03c8ec  mov.w @(0x8c03c98c),r0 */
    r0 = 0x138u;
    /* 8c03c8ee  fmul fr4,fr3 */
    /* 8c03c8f0  fmul fr5,fr3 */
    fr3 = (fr3 * fr4) * fr5;
    /* 8c03c8f2  fmov.s fr3,@(r0,r4) */
    wrf32(r0 + (u32)param_r4, fr3);
    /* 8c03c8f4  fmov.s @(r0,r4),fr3 */
    /* 8c03c8f6  add #-8,r0 */
    /* 8c03c8f8  fmov.s @(r0,r4),fr2 */
    /* 8c03c8fa  mova @(0x8c03c9a4),r0 */
    /* 8c03c8fc  fadd fr3,fr2 */
    fr2 = rdf32((u32)param_r4 + 0x130u) + rdf32((u32)param_r4 + 0x138u);
    /* 8c03c8fe  fmov.s @r0,fr3 */
    fr3 = rdf32(0x8c03c9a4u);
    /* 8c03c900  mov.w @(0x8c03c98e),r0 */
    r0 = 0x134u;
    /* 8c03c902  fmul fr3,fr2 */
    fr2 = fr2 * fr3;
    /* 8c03c904  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + (u32)param_r4, fr2);
    /* 8c03c906  mov.w @(0x8c03c990),r0 */
    /* 8c03c908  fmov.s @(r0,r5),fr2 */
    fr2 = rdf32((u32)param_r5 + 0x2e4u);
    /* 8c03c90a  mov.w @(0x8c03c992),r0 */
    r0 = 0x13cu;
    /* 8c03c90c  fmul fr4,fr2 */
    /* 8c03c90e  fmul fr5,fr2 */
    fr2 = (fr2 * fr4) * fr5;
    /* 8c03c910  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + (u32)param_r4, fr2);
    /* 8c03c912  add #-24,r0 */
    /* 8c03c914  fmov fr4,fr2 */
    /* 8c03c916  fmul fr4,fr2 */
    /* 8c03c918  fmov.s @(r0,r4),fr1 */
    /* 8c03c91a  mova @(0x8c03c9a8),r0 */
    /* 8c03c91c  fmul fr1,fr2 */
    /* 8c03c91e  fmov.s @r0,fr1 */
    /* 8c03c920  mov.w @(0x8c03c98e),r0 */
    /* 8c03c922  fmov.s @(r0,r4),fr0 */
    /* 8c03c924  fmul fr1,fr2 */
    /* 8c03c926  fneg fr2 */
    /* 8c03c928  fdiv fr0,fr2 */
    fr2 = (-(((fr4 * fr4) * rdf32((u32)param_r4 + 0x124u)) * rdf32(0x8c03c9a8u))) / rdf32((u32)param_r4 + 0x134u);
    /* 8c03c92a  add #-20,r0 */
    r0 = 0x120u;
    /* 8c03c92c  mov.l @(0x8c03c994),r3 */
    /* 8c03c92e  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + (u32)param_r4, fr2);
    /* 8c03c930  add #-64,r0 */
    /* 8c03c932  mov.l r3,@(r0,r4) */
    wr32((u32)param_r4 + 0xe0u, 0x8c03c822u);
    /* 8c03c934  add #4,r0 */
    r0 = 0xe4u;
    /* 8c03c936  mov #0,r2 */
    r2 = 0x0u;
    /* 8c03c938  rts; 8c03c93a  mov.l r2,@(r0,r4) */
    wr32(r0 + (u32)param_r4, r2);
    return;
}
