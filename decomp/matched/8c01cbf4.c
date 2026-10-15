#include "tc_rt.h"

u32 fn_8c01cbf4(f32 param_fr4, u32 param_r4)
{
    TcArgs args = {0};
    f32 fr0;
    f32 fr3;

    /* fmov.s fr4,@r15 in the bsr delay slot: r15 is 0x8cffdff8 at the call */
    wrf32(0x8cffdff8, param_fr4);

    args.r[0] = param_r4;
    args.fr[0] = param_fr4;
    fr0 = tc_callf(0x8c01c0e8, &args);

    /* fmov.s @r15,fr3 */
    fr3 = rdf32(0x8cffdff8);

    /* fmov fr0,fr4 ; fcmp/gt fr3,fr4 ; movt r0 */
    return (fr0 > fr3) ? 1u : 0u;
}
