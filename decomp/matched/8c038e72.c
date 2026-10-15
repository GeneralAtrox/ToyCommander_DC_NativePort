#include "tc_rt.h"

u32 fn_8c038e72(u32 param_1)
{
    s32 count;
    u32 ptr;
    s32 v;
    TcArgs args = { { 0u, 0u, 0u, 0u }, { 0.0f } };

    count = (s32)rd32(0x8c0a72c0u);
    ptr = 0x8c0d58a4u;
    if (count <= 0) {
        return 1;
    }
    do {
        v = (s32)rd32(rd32(ptr) + 224u);
        if (v > 0) {
            args.r[0] = rd32(ptr);
            args.r[1] = param_1;
            if (tc_call(0x8c038d5a, &args) != 0) {
                return 0;
            }
        }
        count = count - 1;
        ptr = ptr + 4u;
    } while (count > 0);
    return 1;
}
