#include "tc_rt.h"

u32 fn_8c04f8c8(u32 param_1, u32 param_2)
{
    TcArgs args = { { 8u, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    u32 r;

    /* jsr @r3 -> 0x8c04f0cc, r4 = 8 */
    r = tc_call(0x8c04f0ccu, &args);

    /* mov.l r2,@(0x4,r4); mov.l r3,@r4 */
    wr32(r + 4u, param_2);
    wr32(r, param_1);

    return r;
}
