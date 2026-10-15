#include "tc_rt.h"

u32 fn_8c045998(s32 param_1)
{
    u32 p;
    u32 a;
    u32 g;
    u32 b;
    u32 x;
    u32 y;
    u32 iv10;
    u32 row0;
    u32 row;
    u32 local34;
    u32 slot;
    u32 node;
    u32 n;
    u32 m;
    u32 ret;
    s32 i;
    s32 j;
    s32 k;
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};

    p = (u32)param_1;
    a = rd32(p + 0x108u);
    if (rd32(a + 0x34u) == 0u) {
        return 0;
    }
    g = rd32(0x8c0c78a0u);
    b = rd32(g + 0xccu);
    if (rd32(p + 0xacu) == 0xffffffffu) {
        return 0;
    }
    wr32(b, rd32(b) + 1u);
    y = rd32(b + 0x40u);
    x = rd32(b + 0x3cu);
    iv10 = y * x;
    local34 = rd32(p + 0xb4u) * iv10;
    row0 = rd32(p + 0xb0u) * x;
    i = (s32)rd32(p + 0xb4u);
    while (i < (s32)rd32(p + 0xc0u)) {
        row = row0;
        j = (s32)rd32(p + 0xb0u);
        while (j < (s32)rd32(p + 0xbcu)) {
            k = (s32)rd32(p + 0xacu);
            while (k < (s32)rd32(p + 0xb8u)) {
                slot = b + 0xacu + 12u * (local34 + (u32)k + row);
                node = rd32(slot);
                while (node != 0u) {
                    if (rd32(node + 8u) == 1u) {
                        n = rd32(node + 4u);
                        if (rd32(n + 0x6cu) != rd32(b)) {
                            wr32(n + 0x6cu, rd32(b));
                            if (n != p) {
                                if ((rd32(n + 0x64u) & 2u) == 0u && (rd32(n + 0x64u) & 4u) != 0u) {
                                    m = rd32(n + 0x108u);
                                    if (rd32(m + 0x34u) != 0u) {
                                        args.r[0] = a;
                                        args.r[1] = m;
                                        ret = tc_call(0x8c05f9bcu, &args);
                                        if (ret != 0u) {
                                            return 1;
                                        }
                                    }
                                }
                            }
                        }
                    }
                    node = rd32(node);
                }
                k++;
            }
            j++;
            row += rd32(b + 0x3cu);
        }
        i++;
        local34 += iv10;
    }
    return 0;
}
