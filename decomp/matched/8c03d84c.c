#include "tc_rt.h"

void fn_8c03d84c(u32 param_1)
{
    /* r13: global table cursor, r12: loop counter, r9: param_1 */
    u32 r13 = 0x8c0d5904u;
    u32 r12 = 0;
    u32 r9 = param_1;
    TcArgs args = { { 0, 0, 0, 0 }, { 0 } };

    do {
        wr32(r13 + 540u, 0);
        args.r[0] = rd32(r13 + 544u);
        args.r[1] = r12;
        args.r[2] = r9;
        (void)tc_call(0x8c01ad5eu, &args);
        r12 = r12 + 1u;
        r13 = r13 + 620u;

        wr32(r13 + 540u, 0);
        args.r[0] = rd32(r13 + 544u);
        args.r[1] = r12;
        args.r[2] = r9;
        (void)tc_call(0x8c01ad5eu, &args);
        r12 = r12 + 1u;
        r13 = r13 + 620u;
    } while ((s32)r12 < 4);
}
