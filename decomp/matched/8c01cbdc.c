#include "tc_rt.h"

u32 fn_8c01cbdc(f32 param_fr4, u32 param_r4)
{
    TcArgs args = { 0 };
    f32 fr0;
    f32 fr3;
    u32 t;

    /* sts.l PR,@-r15 ; add #-0x4,r15 : r15 = 0x8cffdff8 */
    /* bsr 0x8c01c0e8, delay slot fmov.s fr4,@r15 */
    wrf32(0x8cffdff8u, param_fr4);
    args.r[0] = param_r4;
    args.fr[0] = param_fr4;
    fr0 = tc_callf(0x8c01c0e8u, &args);

    /* fmov.s @r15,fr3 ; fmov fr0,fr4 ; fcmp/gt fr3,fr4 ; movt r0 */
    fr3 = rdf32(0x8cffdff8u);
    t = (fr0 > fr3) ? 1u : 0u;

    /* add #0x4,r15 ; lds.l @r15+,PR ; rts ; _xor #0x1,r0 */
    return t ^ 1u;
}
