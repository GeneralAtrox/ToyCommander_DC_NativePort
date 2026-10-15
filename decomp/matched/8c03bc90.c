#include "tc_rt.h"

void fn_8c03bc90(s32 param_1)
{
    u32 a;
    u32 b;
    u32 c;
    u32 p;
    u32 arr;
    s32 i;

    a = rd32((u32)param_1 + 0x10cu);
    b = rd32(a + 0x20cu);
    c = rd32(a + 0x210u);
    p = rd32(b + 0x4cu);

    if ((s32)rd32(c + 0x1cu) == 1) {
        return;
    }

    arr = rd32(c + 0x24u);
    if ((s32)rd32(c + 0x20u) == (s32)(rd32(p) - 1u)) {
        i = 0;
    } else {
        i = (s32)(rd32(c + 0x20u) + 1u);
    }

    wr32(c + 0x20u, 0xffffffffu);
    while (i < (s32)rd32(p)) {
        if (rd32(arr + (u32)i * 4u) != 0) {
            wr32(c + 0x20u, (u32)i);
            return;
        }
        i = (s32)((u32)i + 1u);
    }

    if ((s32)rd32(c + 0x20u) == -1) {
        i = 0;
        while (i < (s32)rd32(p)) {
            if (rd32(arr + (u32)i * 4u) != 0) {
                wr32(c + 0x20u, (u32)i);
                return;
            }
            i = (s32)((u32)i + 1u);
        }
    }
}
