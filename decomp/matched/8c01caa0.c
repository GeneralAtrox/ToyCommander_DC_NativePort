#include "tc_rt.h"

u32 fn_8c01caa0(s32 param_1, u32 param_r4)
{
    TcArgs args = {0};
    u32 r0;
    u32 r2;

    /* sts.l PR,@-r15: PR is not visible to C code, so its save slot is not modelled. */
    /* add #-0x4,r15; the delay slot of bsr stores r5 to @r15 (0x8cffdff8) before the call. */
    wr32(0x8cffdff8, (u32)param_1);
    args.r[0] = param_r4;
    args.r[1] = (u32)param_1;
    args.s[0] = (u32)param_1;
    r0 = tc_call(0x8c01ca2c, &args);

    /* mov.l @r15,r2; cmp/ge r4,r2 (r4 = r0 from the call); movt r0 */
    r2 = rd32(0x8cffdff8);
    return (s32)r2 >= (s32)r0 ? 1u : 0u;
}
