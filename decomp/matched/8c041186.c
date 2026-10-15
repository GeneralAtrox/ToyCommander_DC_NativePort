#include "tc_rt.h"

void fn_8c041186(void)
{
    u32 value = rd32(0x8c0d6474);

    if (value != 0) {
        TcArgs args = { { value, 0, 0, 0 }, { 0 } };
        tc_call(0x8c04f102, &args);
        wr32(0x8c0d6474, 0);
    }
}
