#include "tc_rt.h"

u32 fn_8c010390(void)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    u32 base = rd32(0x8c0c78a0);
    u32 value = rd32(base + 228);

    if (value == 0) {
        return 0;
    }

    args.r[0] = value;
    (void)tc_call(0x8c04f102, &args);

    base = rd32(0x8c0c78a0);
    wr32(base + 228, 0);
    base = rd32(0x8c0c78a0);
    wr32(base + 232, 0);
    return 1;
}
