#include "tc_rt.h"

void fn_8c045d54(s32 param_1)
{
    u32 p;
    u32 state;
    u32 tbl;
    u32 stride;
    u32 a;
    u32 row;
    u32 col0;
    u32 col;
    u32 i;
    u32 j;
    u32 k;
    u32 node;
    u32 ip;
    u32 arg;

    p = (u32)param_1;
    state = rd32(rd32(0x8c0c78a0u) + 0xccu);
    tbl = state + 0xacu;
    wr32(state + 4u, rd32(state + 4u) + 1u);
    a = rd32(state + 0x3cu);
    stride = rd32(state + 0x40u) * a;
    row = rd32(p + 0x10u) * stride;
    col0 = rd32(p + 0xcu) * a;
    i = rd32(p + 0x10u);

    while ((s32)i < (s32)rd32(p + 0x1cu)) {
        col = col0;
        j = rd32(p + 0xcu);
        while ((s32)j < (s32)rd32(p + 0x18u)) {
            k = rd32(p + 0x8u);
            while ((s32)k < (s32)rd32(p + 0x14u)) {
                node = rd32(tbl + (k + row + col) * 12u + 8u);
                while (node != 0u) {
                    if (rd32(node + 8u) == 2u) {
                        ip = rd32(node + 4u);
                        if (rd32(ip + 0x70u) != rd32(state + 4u)) {
                            wr32(ip + 0x70u, rd32(state + 4u));
                            arg = rd32(ip + 0x108u);
                            if ((rd32(arg + 0x30u) & 0x80000000u) != 0u) {
                                TcArgs args = {{arg, 0x80000000u, 0u, 0u}, {0.0f}};
                                (void)tc_call(0x8c053f18u, &args);
                            }
                        }
                    }
                    node = rd32(node);
                }
                k++;
            }
            col += rd32(state + 0x3cu);
            j++;
        }
        i++;
        row += stride;
    }
}
