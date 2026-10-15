#include "tc_rt.h"

u32 fn_8c05740c(u32 param_1)
{
    TcArgs args = {{param_1, 0x24, 0, 0}, {0}, {0}};
    f32 f;
    u32 g;

    if (param_1 == 0) {
        return 0;
    }
    if (rd32(0x8c0a7bcc) == 0) {
        return 0;
    }
    tc_call(0x8c04eed8, &args);
    g = rd32(0x8c0fce28);
    if (g == 1 || g == 3) {
        if (g == 3) {
            wr32(param_1 + 0x8, 5);
        }
        wr32(param_1 + 0xc, 5);
        wr32(param_1 + 0x10, 5);
        wr32(param_1 + 0x14, 5);
    } else if (g == 4 || g == 5) {
        if (g == 5) {
            wr32(param_1 + 0x8, 8);
        }
        wr32(param_1 + 0xc, 8);
        wr32(param_1 + 0x10, 8);
        wr32(param_1 + 0x14, 8);
    } else {
        wr32(param_1 + 0xc, 5);
        wr32(param_1 + 0x10, 6);
        wr32(param_1 + 0x14, 5);
    }
    f = rdf32(0x8c0fc430);
    wr32(param_1, (u32)sh4_ftrc(f));
    f = rdf32(0x8c0fce18);
    wr32(param_1 + 0x4, (u32)sh4_ftrc(f));
    return 1;
}
