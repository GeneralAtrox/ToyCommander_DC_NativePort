#include "tc_rt.h"

u32 fn_8c063198(u32 param_1, u32 param_2, u32 param_3)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};

    /* jsr @r3 -> 0x8c061498; r4 = param_2 (delay slot), r5 and r6 still hold param_2 and param_3 */
    args.r[0] = param_2;
    args.r[1] = param_2;
    args.r[2] = param_3;
    (void)tc_callf(0x8c061498, &args);

    /* jsr @r3 -> 0x8c061bbc; r4 = param_1 (delay slot), r5 = param_3 */
    args.r[0] = param_1;
    args.r[1] = param_3;
    (void)tc_call(0x8c061bbc, &args);

    return param_1;
}
