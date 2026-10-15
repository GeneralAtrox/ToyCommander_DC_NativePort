#include "tc_rt.h"

s32 fn_8c0186da(s32 param_1)
{
    TcArgs args = {0};
    TcArgs args2 = {0};
    u32 r12;
    u32 base;
    u32 ret;
    u32 ptr;
    u32 count;
    s32 n;

    /* mov.l r4,@r15: local slot at r15 (0x8cffdfec after the pushes and add #-4) */
    wr32(0x8cffdfecu, (u32)param_1);

    /* r12 = param_1 * 0x60 */
    r12 = (u32)param_1 * 0x60u;

    base = rd32(0x8c0c78a0u);
    args.r[0] = r12;
    ret = tc_call(0x8c04f0cc, &args);
    wr32(base + 0x118u, ret);

    base = rd32(0x8c0c78a0u);
    if (rd32(base + 0x118u) == 0) {
        return 0;
    }

    wr32(rd32(0x8c0c78a0u) + 0x124u, (u32)param_1);
    wr32(rd32(0x8c0c78a0u) + 0x128u, 0);
    wr32(rd32(0x8c0c78a0u) + 0x11cu, 0);

    base = rd32(0x8c0c78a0u);
    wr32(base + 0x120u, rd32(base + 0x118u));

    ptr = rd32(0x8c0c78a0u);
    ptr = rd32(ptr + 0x118u);
    count = rd32(rd32(0x8c0c78a0u) + 0x124u);

    n = (s32)count;
    if (n > 0) {
        do {
            n = n - 1;
            wr32(ptr, 0);
            wr32(ptr + 0x5cu, 0);
            ptr = ptr + 0x60u;
        } while (n > 0);
    }

    args2.r[0] = 0x1eu;
    args2.r[1] = 0x8c0c6cb4u;
    (void)tc_call(0x8c050fe8u, &args2);

    return (s32)r12;
}
