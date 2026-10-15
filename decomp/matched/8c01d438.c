#include "tc_rt.h"

u32 fn_8c01d438(u32 param_1)
{
    TcArgs args = {0};
    u32 r0;

    /* mov.l r4,@r15: param_1 saved in the frame slot at 0x8cffdff4 */
    wr32(0x8cffdff4u, param_1);

    /* mov #0x2,r5 and the jsr delay slot mov.l @r4,r4 (r4 still holds param_1 here) */
    args.r[0] = rd32(param_1);
    args.r[1] = 2;

    /* jsr @r3 -> 0x8c016344 */
    r0 = tc_call(0x8c016344u, &args);

    /* mov.l r0,@r8 with r8 = param_1 */
    wr32(param_1, r0);

    /* mov #0x0,r0 */
    return 0;
}
