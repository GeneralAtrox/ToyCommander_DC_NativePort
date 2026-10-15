#include "tc_rt.h"

f32 fn_8c06377a(s32 param_r4, s32 param_r5)
{
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    f32 fr0;
    f32 fr2;
    f32 fr3;

    args.r[0] = (u32)param_r4;
    args.r[1] = (u32)param_r5;

    /* jsr @r3 (0x8c0612cc): result in fr0, copied to fr3 */
    fr3 = tc_callf(0x8c0612ccu, &args);

    /* fmov.s @(r0,r2),fr2 with r0 = 0xc; fmov.s @(r0,r3),fr0 */
    fr2 = rdf32((u32)param_r4 + 12u);
    fr0 = rdf32((u32)param_r5 + 12u);

    /* fmac fr0,fr2,fr3: fr3 = fr0 * fr2 + fr3 */
    fr3 = fr0 * fr2 + fr3;

    /* fmov fr3,fr0 in the rts delay slot */
    return fr3;
}
