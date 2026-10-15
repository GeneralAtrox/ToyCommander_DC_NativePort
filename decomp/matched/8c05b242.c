#include "tc_rt.h"

void fn_8c05b242(s32 param_2, s32 param_3)
{
    TcArgs args = {0};
    u32 sp;
    u32 r2;
    u32 r3;
    f32 fr4;

    /* sts.l PR,@-r15 is not reproduced: PR is not visible to this function. */
    /* add #-0x14,r15: r15 = 0x8cffe000 - 0x18 */
    sp = 0x8cffe000u - 0x18u;

    wr32(sp, (u32)param_2);
    wr32(sp + 0x4u, (u32)param_3);
    r3 = rd32(sp);
    fr4 = rdf32(r3 + 0x18u);

    args.r[0] = sp + 0x8u;
    args.r[1] = r3 + 0xcu;
    args.fr[0] = fr4;
    (void)tc_call(0x8c05a85cu, &args);

    r2 = rd32(sp + 0x4u);
    args.r[0] = r2 + 0x24u;
    args.r[1] = sp + 0x8u;
    wr32(sp, r2);
    (void)tc_call(0x8c05a876u, &args);
}
