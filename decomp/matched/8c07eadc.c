#include "tc_rt.h"

u32 fn_8c07eadc(u32 param_r4, u32 param_r5, f32 param_fr4, f32 param_fr5)
{
    TcArgs args;
    u32 sp;
    u32 r0v;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    s32 t;

    /* sts.l PR,@-r15 : PR slot at 0x8cffdffc (PR value is not visible here) */
    wr32(0x8cffdffcu, 0u);
    /* add #-0x10,r15 : frame base */
    sp = 0x8cffdfecu;

    wr32(sp + 0xcu, param_r4);      /* mov.l r4,@(0xc,r15) */
    wrf32(sp + 0x8u, param_fr4);    /* fmov fr4,@(r0,r15), r0=8 */
    wr32(sp + 0x0u, param_r5);      /* mov.l r5,@r15 */
    wrf32(sp + 0x4u, param_fr5);    /* fmov fr5,@(r0,r15), r0=4 */

    /* mov.l @(0xc,r15),r5 ; jsr @r3 ; mov.l @r15,r4 (delay slot) */
    args.r[1] = rd32(sp + 0xcu);
    args.r[0] = rd32(sp + 0x0u);
    args.fr[0] = param_fr4;
    args.fr[1] = param_fr5;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    args.s[0] = 0u;
    args.s[1] = 0u;
    args.s[2] = 0u;
    args.s[3] = 0u;
    args.s[4] = 0u;
    args.s[5] = 0u;
    args.s[6] = 0u;
    args.s[7] = 0u;
    args.rlo[0] = 0u;
    args.rlo[1] = 0u;
    args.rlo[2] = 0u;
    args.rlo[3] = 0u;
    fr0 = tc_callf(0x8c061378u, &args);

    r0v = 4u;
    fr1 = fr0;                              /* fmov fr0,fr1 */
    fr3 = rdf32(sp + r0v);                  /* fmov.s @(r0,r15),fr3 */
    r0v = 8u;
    fr4 = rdf32(sp + r0v);                  /* fmov.s @(r0,r15),fr4 */
    fr2 = rdf32(0x8c07edf4u);               /* mova + fmov.s @r0,fr2 */
    fr4 = fr4 + fr3;                        /* fadd fr3,fr4 */
    fr0 = fr4;                              /* fmov fr4,fr0 */
    fr2 = fr0 * fr4 + fr2;                  /* fmac fr0,fr4,fr2 */

    /* fcmp/gt fr2,fr1 : T = fr1 > fr2 ; movt r0 ; xor #1,r0 */
    t = (fr1 > fr2) ? 1 : 0;
    r0v = (u32)t;
    r0v = r0v ^ 1u;
    return r0v;
}
