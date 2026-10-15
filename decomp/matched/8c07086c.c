#include "tc_rt.h"

void fn_8c07086c(f32 param_fr4)
{
    TcArgs a = {0};
    u32 g;
    int do_store = 1;

    g = rd32(0x8c0a89a0u);
    if (g != 0x8c070340u) {
        if (g != 0x8c070540u) {
            do_store = 0;
        } else {
            a.r[0] = rd32(0x8c110df0u);
            a.r[1] = 1u;
            a.fr[0] = param_fr4;
            sh4_set_r(14, sh4_r(14));
            (void)tc_call(0x8c0703f4u, &a);
        }
    }
    if (do_store) {
        wr32(sh4_r(14) - 0x40u, 0xf0000000u);
    }
    wr32(0x8c0a89a0u, 0x8c0707d4u);
}
