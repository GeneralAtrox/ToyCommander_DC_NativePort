#include "tc_rt.h"

void fn_8c043af4(u32 param_1, u32 param_2)
{
    TcArgs args = {0};
    TcArgs none = {0};
    u32 g;
    u32 a;
    u32 n5;
    u32 n10;
    u32 stk0;
    u32 stk4;
    u32 stk8;
    u32 stk14;
    u32 y;
    u32 yoff;
    u32 k;
    u32 x;
    u32 p;
    u32 q;
    u32 v;

    g = rd32(0x8c0c78a0u);
    a = rd32(g + 204u);
    args.r[0] = param_2 + 8u;
    args.r[1] = param_1;
    args.r[2] = 0x18u;
    (void)tc_call(0x8c04efa8u, &args);

    stk8 = a + 172u;
    n5 = rd32(a + 0x3cu);
    n10 = rd32(a + 0x40u) * n5;
    stk4 = rd32(param_1 + 8u);
    stk0 = stk4 * n10;
    stk14 = rd32(param_1 + 4u) * n5;

    while ((s32)stk4 < (s32)rd32(param_1 + 0x14u)) {
        y = rd32(param_1 + 4u);
        yoff = stk14;
        while ((s32)y < (s32)rd32(param_1 + 0x10u)) {
            k = rd32(param_1);
            while ((s32)k < (s32)rd32(param_1 + 0xcu)) {
                wr32(a + 0x58u, rd32(a + 0x58u) + 1u);
                x = stk0 + k + yoff;
                p = tc_call(0x8c04362cu, &none);
                q = x * 12u + stk8;
                k = k + 1u;
                v = rd32(q + 8u);
                wr32(p, v);
                v = rd32(param_2 + 4u);
                wr32(p + 4u, v);
                v = rd32(param_2);
                wr32(p + 8u, v);
                wr32(q + 8u, p);
            }
            y = y + 1u;
            yoff = yoff + rd32(a + 0x3cu);
        }
        stk4 = stk4 + 1u;
        stk0 = stk0 + n10;
    }
}
