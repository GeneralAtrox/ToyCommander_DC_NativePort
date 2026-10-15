#include "tc_rt.h"

u32 fn_8c0749e8(s32 param_1, u32 param_2, u32 param_3)
{
    u32 r0;
    TcArgs args = { { 0u, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                    { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u }, { 0u, 0u, 0u, 0u } };

    /* mov.l r6,@r15 : r15 = 0x8cffe000 - 4 */
    wr32(0x8cffdffcu, param_3);

    r0 = rd32((u32)param_1 + 8u);
    if (r0 == 4u) {
        /* tail call 0x8c08ef84 with r4 = param_3 (from @r15), r5 = param_2 */
        args.r[0] = param_3;
        args.r[1] = param_2;
        args.r[2] = param_3;
        args.r[3] = 0u;
        return tc_call(0x8c08ef84u, &args);
    }

    /* mov.b @r5+,r3 ; mov.l r3,@r2 with r2 = param_3 */
    {
        u32 byte_val = (u32)(s32)(s8)rd8(param_2);
        wr32(param_3, byte_val);
    }
    /* mov r5,r0 : r0 = param_2 + 1 */
    return param_2 + 1u;
}
