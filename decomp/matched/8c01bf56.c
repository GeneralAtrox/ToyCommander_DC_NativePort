#include "tc_rt.h"

/* Argument block for a call to 0x8c01c0e8. context.md lists only r4 as compared. */
static TcArgs make_args(u32 r4)
{
    TcArgs a;
    u32 i;

    a.r[0] = r4;
    a.r[1] = 0u;
    a.r[2] = 0u;
    a.r[3] = 0u;
    for (i = 0u; i < 8u; i++) {
        a.fr[i] = 0.0f;
        a.s[i] = 0u;
    }
    for (i = 0u; i < 4u; i++) {
        a.rlo[i] = 0u;
    }
    return a;
}

f32 fn_8c01bf56(u32 param_r4)
{
    TcArgs args;
    u32 r4_reload;
    f32 fr0_first;
    f32 fr0_second;
    f32 fr0_saved;

    /* sts.l PR,@-r15 ; add #-8,r15  -> r15 = 0x8cffdff4 */
    /* mov.l r4,@r15 */
    wr32(0x8cffdff4u, param_r4);

    /* bsr 0x8c01c0e8 */
    args = make_args(param_r4);
    fr0_first = tc_callf(0x8c01c0e8u, &args);

    /* mov #4,r0 ; fmov fr0,@(r0,r15) */
    wrf32(0x8cffdff8u, fr0_first);

    /* bsr 0x8c01c0e8 ; _mov.l @r15,r4 */
    r4_reload = rd32(0x8cffdff4u);
    args = make_args(r4_reload);
    fr0_second = tc_callf(0x8c01c0e8u, &args);

    /* mov #4,r0 ; fmov fr0,fr4 ; fmov.s @(r0,r15),fr0 */
    fr0_saved = fr0_second;
    fr0_first = rdf32(0x8cffdff8u);

    /* add #8,r15 ; lds.l @r15+,PR ; rts ; _fsub fr4,fr0 */
    return fr0_first - fr0_saved;
}
