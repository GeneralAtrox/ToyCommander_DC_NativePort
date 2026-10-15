#include "tc_rt.h"

void fn_8c0614c0(u32 param_r4)
{
    TcArgs args = { { param_r4, 0u, 0u, 0u }, { 0.0f }, { 0u }, { 0u } };
    u32 r4;

    /* sts PR,r5: r5 is only used by the final jmp @r5, which returns to the caller. */

    /* fldi1 fr3 (delay slot of bsr, so it runs before the call) */
    sh4_set_fr(3, 1.0f);

    /* bsr 0x8c0613f4 */
    (void)tc_callf(0x8c0613f4u, &args);

    /* fmov.s @r4+,fr2; fneg fr2 */
    r4 = param_r4;
    sh4_set_fr(2, -rdf32(r4));
    r4 += 4u;

    /* fmov.s @r4+,fr1; fneg fr1 */
    sh4_set_fr(1, -rdf32(r4));
    r4 += 4u;

    /* fmov.s @r4,fr0; fneg fr0 */
    sh4_set_fr(0, -rdf32(r4));

    /* ftrv xmtrx,fv0 */
    sh4_ftrv_fv(0);

    /* fschg */
    sh4_fschg();

    /* fmov fr0,fr13: xf12 = fr0, xf13 = fr1 */
    sh4_set_xf(12, sh4_fr(0));
    sh4_set_xf(13, sh4_fr(1));

    /* fmov fr2,fr15: xf14 = fr2, xf15 = fr3 */
    sh4_set_xf(14, sh4_fr(2));
    sh4_set_xf(15, sh4_fr(3));

    /* jmp @r5; _fschg (delay slot, runs before the jump) */
    sh4_fschg();
}
