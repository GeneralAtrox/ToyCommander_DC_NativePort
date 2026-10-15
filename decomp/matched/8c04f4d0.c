#include "tc_rt.h"

void fn_8c04f4d0(void)
{
    TcArgs args = {0};
    u32 global = 0x8c0a76b4;
    u32 count = rd32(global);

    if (count != 0) {
        tc_call(0x8c04f42e, &args);
        count = rd32(global);
        wr32(global, count - 1);
    }
}
