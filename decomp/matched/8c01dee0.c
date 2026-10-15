#include "tc_rt.h"

/* One call to 8c01c0e8 with r4 = param_1; its fr0 return is what the original stores. */
static f32 call_8c01c0e8(u32 param_1)
{
    TcArgs a = { { param_1, 0, 0, 0 }, { 0 }, { 0 }, { 0 } };
    return tc_callf(0x8c01c0e8u, &a);
}

u32 fn_8c01dee0(u32 param_1)
{
    /* Frame: r15 = 0x8cffe000 - 4 (r13 save) - 4 (PR save) - 0x14 = 0x8cffdfe4.
     * The r13 and PR save slots hold caller values that this runtime does not expose, so they are not written. */
    f32 c1;
    f32 c2;
    f32 c3;
    f32 c4;
    f32 c5;
    f32 c6;
    TcArgs a = { { 0 }, { 0 }, { 0 }, { 0 } };

    c1 = call_8c01c0e8(param_1);
    wrf32(0x8cffdfe4u, c1);
    c2 = call_8c01c0e8(param_1);
    wrf32(0x8cffdfe8u, c2);
    c3 = call_8c01c0e8(param_1);
    wrf32(0x8cffdfecu, c3);
    c4 = call_8c01c0e8(param_1);
    wrf32(0x8cffdff0u, c4);
    c5 = call_8c01c0e8(param_1);
    wrf32(0x8cffdff4u, c5);
    c6 = call_8c01c0e8(param_1);

    /* fr4=c1, fr5=c2, fr6=c3, fr7=c4, fr8=c5 (reloaded from the frame), fr9=c6 (fr0 copy). r4 is still param_1. */
    a.r[0] = param_1;
    a.fr[0] = c1;
    a.fr[1] = c2;
    a.fr[2] = c3;
    a.fr[3] = c4;
    a.fr[4] = c5;
    a.fr[5] = c6;
    (void)tc_callf(0x8c022ab6u, &a);

    return 0;
}
