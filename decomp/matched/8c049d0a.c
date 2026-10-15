#include "tc_rt.h"

u32 fn_8c049d0a(void)
{
    TcArgs args = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};

    if (rd32(0x8c0d9044) != 0) {
        return rd32(0x8c0d904c);
    }
    (void)tc_call(0x8c049cd6, &args);
    wr32(0x8c0d904c, 0);
    args.r[0] = 0x7f;
    (void)tc_call(0x8c04a8b4, &args);
    wr32(0x8c0d9044, 1);
    return tc_call(0x8c049bfc, &args);
}
