#include "tc_rt.h"

void fn_8c0163a4(u32 param_1, u32 param_2, u32 param_3, u32 param_r4)
{
    TcArgs args = { { 0 }, { 0 }, { 0 }, { 0 } };
    u32 r_a;
    u32 r_b;
    u32 r_c;

    /* jsr 8c067d18 with r0 = 10, r1 = r4 */
    args.r[0] = param_r4;
    args.r[1] = param_1;
    args.r[2] = param_2;
    args.r[3] = param_3;
    args.rlo[0] = 10;
    args.rlo[1] = param_r4;
    args.rlo[2] = 0;
    args.rlo[3] = 0x8c067d18;
    r_a = tc_call(0x8c067d18, &args);

    /* jsr 8c067d18 with r0 = 100, r1 = r_a */
    args.rlo[0] = 100;
    args.rlo[1] = r_a;
    args.rlo[2] = 0x8c067d18;
    args.rlo[3] = 0x8c067d18;
    r_b = tc_call(0x8c067d18, &args);

    /* jsr 8c067d18 with r0 = 60, r1 = r_b, r4 = r_b */
    args.r[0] = r_b;
    args.rlo[0] = 60;
    args.rlo[1] = r_b;
    args.rlo[2] = 0x8c067d18;
    args.rlo[3] = 100u * r_b;
    r_c = tc_call(0x8c067d18, &args);

    wr32(param_1, r_c);
    wr32(param_2, r_b - 60u * r_c);
    wr32(param_3, r_a - 100u * r_b);
}
