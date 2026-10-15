#include "tc_rt.h"

void fn_8c061bbc(u32 param_1, u32 param_2)
{
    f32 v[4];

    v[3] = 1.0f;                       /* fldi1 fr3 (bra delay slot) */
    param_1 += 8;                      /* add #0x8,r4 */
    v[2] = rdf32(param_2);             /* fmov.s @r5+,fr2 */
    v[1] = rdf32(param_2 + 4);         /* fmov.s @r5+,fr1 */
    v[0] = rdf32(param_2 + 8);         /* fmov.s @r5,fr0 */
    sh4_ftrv(v);                       /* ftrv xmtrx,fv0 */
    wrf32(param_1, v[0]);              /* fmov.s fr0,@r4 */
    wrf32(param_1 - 4, v[1]);          /* fmov.s fr1,@-r4 */
    wrf32(param_1 - 8, v[2]);          /* fmov.s fr2,@-r4 (rts delay slot) */
}
