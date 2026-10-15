#include "tc_rt.h"

f32 fn_8c01bf26(u32 param_r4)
{
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    u32 r0;

    /* bsr 0x8c01ca2c: r4 is still the parameter */
    args.r[0] = param_r4;
    r0 = tc_call(0x8c01ca2c, &args);

    /* mov r0,r4 (delay slot of jsr @r2) then jsr 0x8c0268ec */
    args.r[0] = r0;
    r0 = tc_call(0x8c0268ec, &args);

    /* fmov.s @r0,fr0 (delay slot of rts) */
    return rdf32(r0);
}
