#include "tc_rt.h"

u32 fn_8c01d73a(u32 param_2)
{
    /* r15 is 0x8cffe000 at entry. The original pushes r13 and PR (8 bytes) and then
     * subtracts 0xc, so its locals start at 0x8cffe000 - 0x14. */
    u32 frame = 0x8cffe000u - 0x14u;
    TcArgs args = {{0}, {0}, {0}, {0}};
    u32 ret_ca2c;
    f32 fr_a;
    f32 fr_b;
    f32 fr_c;

    args.r[0] = param_2;
    ret_ca2c = tc_call(0x8c01ca2c, &args);
    wr32(frame + 0, ret_ca2c);

    fr_a = tc_callf(0x8c01c0e8, &args);
    wrf32(frame + 4, fr_a);

    fr_b = tc_callf(0x8c01c0e8, &args);
    wrf32(frame + 8, fr_b);

    fr_c = tc_callf(0x8c01c0e8, &args);

    args.r[0] = ret_ca2c;
    args.fr[0] = fr_a;
    args.fr[1] = fr_b;
    args.fr[2] = fr_c;
    (void)tc_call(0x8c01eefa, &args);

    return 0;
}
