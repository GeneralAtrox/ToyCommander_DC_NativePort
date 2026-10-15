#include "tc_rt.h"

u32 fn_8c01cc0a(f32 param_fr4, u32 param_r4)
{
    TcArgs args = {{0}};
    f32 fr0;
    f32 fr3;
    f32 fr4;

    /* sts.l PR,@-r15 is not emitted here: PR is not visible through tc_rt.h. */

    /* add #-0x4,r15; bsr 0x8c01c0e8 with delay slot fmov.s fr4,@r15 */
    wrf32(0x8cffdff8u, param_fr4);
    args.r[0] = param_r4;
    args.fr[0] = param_fr4;
    fr0 = tc_callf(0x8c01c0e8u, &args);

    /* fmov.s @r15,fr3; fmov fr0,fr4 */
    fr3 = rdf32(0x8cffdff8u);
    fr4 = fr0;

    /* fcmp/gt fr4,fr3; movt r0; xor #0x1,r0 */
    return (fr3 > fr4) ? 0u : 1u;
}
