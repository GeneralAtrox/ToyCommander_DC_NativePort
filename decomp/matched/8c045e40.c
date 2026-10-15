#include "tc_rt.h"

u32 fn_8c045e40(s32 param_1, s32 param_2)
{
    TcArgs args = {{0}, {0}, {0}};
    u32 base = (u32)param_1;
    u32 r9 = rd32(base + 0x108u);
    u32 a = base + 0xacu;
    u32 p11;
    u32 pp;
    u32 q;
    u32 a2;
    u32 m1;
    u32 kbase;
    u32 r8_init;
    u32 r8;
    u32 k;
    u32 j;
    u32 i;
    u32 idx;
    u32 node;
    u32 n;
    u32 y;
    u32 ret;

    if (rd32(r9 + 0x34u) == 0u) {
        return 0;
    }
    if (rd32(a) == 0xffffffffu) {
        return 0;
    }

    p11 = rd32(rd32(0x8c0c78a0u) + 0xccu);
    if ((s32)rd32(a) >= (s32)rd32(p11 + 0x3cu) ||
        (s32)rd32(a + 4u) >= (s32)rd32(p11 + 0x40u) ||
        (s32)rd32(a + 8u) >= (s32)rd32(p11 + 0x44u) ||
        (s32)rd32(a + 0xcu) > (s32)rd32(p11 + 0x3cu) ||
        (s32)rd32(a + 0x10u) > (s32)rd32(p11 + 0x40u) ||
        (s32)rd32(a + 0x14u) > (s32)rd32(p11 + 0x44u)) {
        return 0;
    }

    args.r[0] = a;
    args.r[1] = (u32)param_2;
    ret = tc_call(0x8c044870u, &args);
    if (ret != 0u) {
        return 0;
    }

    pp = rd32(rd32(0x8c0c78a0u) + 0xccu);
    wr32(pp, rd32(pp) + 1u);
    q = rd32(p11 + 0x40u);
    a2 = rd32(p11 + 0x3cu);
    m1 = q * a2;
    kbase = rd32(a + 8u) * m1;
    r8_init = rd32(a + 4u) * a2;

    for (k = rd32(a + 8u); (s32)k < (s32)rd32(a + 0x14u); k++, kbase += m1) {
        r8 = r8_init;
        for (j = rd32(a + 4u); (s32)j < (s32)rd32(a + 0x10u); j++, r8 += rd32(p11 + 0x3cu)) {
            for (i = rd32(a); (s32)i < (s32)rd32(a + 0xcu); i++) {
                idx = kbase + i + r8;
                node = rd32(p11 + 0xacu + idx * 12u + 4u);
                while (node != 0u) {
                    if (rd32(node + 8u) == 7u) {
                        n = rd32(node + 4u);
                        if (rd32(n) != rd32(p11)) {
                            wr32(n, rd32(p11));
                            y = rd32(n + 0x60u);
                            if (rd32(y) == (u32)param_2) {
                                args.r[0] = r9 + 0x24u;
                                args.r[1] = y;
                                ret = tc_call(0x8c04993cu, &args);
                                if (ret != 0u) {
                                    return 1;
                                }
                            }
                        }
                    }
                    node = rd32(node);
                }
            }
        }
    }

    return 0;
}
