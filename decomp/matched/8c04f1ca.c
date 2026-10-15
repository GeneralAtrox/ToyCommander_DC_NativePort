#include "tc_rt.h"

s32 fn_8c04f1ca(void)
{
    u32 r4 = 1;
    u32 target;
    TcArgs args = {{1, 1, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};

    /* global 8c0fc0c8 is zero: return 1 */
    if (rd32(0x8c0fc0c8u) == 0) {
        return (s32)r4;
    }

    /* global 8c0a76b0 is already set: return 1 */
    if (rd32(0x8c0a76b0u) != 0) {
        return (s32)r4;
    }

    wr32(0x8c0a76b0u, 1);
    target = rd32(0x8c0fc0c8u);
    r4 = tc_call(target, &args);

    if (r4 == 0) {
        wr32(0x8c0a76b0u, 0);
    }
    return (s32)r4;
}
