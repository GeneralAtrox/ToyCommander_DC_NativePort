#include "tc_rt.h"

u32 fn_8c033d1c(u32 param_1, u32 param_2)
{
    /* Stack slot the original stores r12 into (r15 after the prologue: entry r15 0x8cffe000 - 32). */
    const u32 sp = 0x8cffdfe0u;
    const u32 gaddr = 0x8c0c78a0u;
    u32 r4 = param_1;
    u32 r5 = param_2;
    u32 base;
    u32 e;
    u32 cnt;
    u32 r6;
    u32 r7 = 0u;
    u32 r12;
    u32 r13;
    TcArgs args = {0};

    base = rd32(gaddr);
    if (rd32(base + 0x13cu) == 0u || r5 == 0u) {
        return 0xffffffffu;
    }

    e = rd32(rd32(base + 0x1c8u) + ((r4 - 1u) << 2));
    if (rd32(e + 0x38cu) == 0u) {
        return 0xffffffffu;
    }

    cnt = rd32(e + 0x38cu);
    r12 = base + 0x130u;
    r6 = rd32(base + 0x130u);
    r13 = 0xffffffffu;
    while (r6 != 0u) {
        if (rd32(r6 + 0x14u) == r4) {
            if ((rd32(r6 + 4u) & 4u) != 0u && rd32(r6) < r13 &&
                (r5 == 0xffffffffu || rd32(r6 + 0x10u) == r5)) {
                r7 = r6;
                wr32(sp, r12);
                r13 = rd32(r6);
            }
            cnt = cnt - 1u;
            if (cnt == 0u) {
                break;
            }
        }
        r12 = r6 + 8u;
        r6 = rd32(r6 + 8u);
    }

    if (r7 == 0u) {
        r13 = 0xffffffffu;
    } else {
        u32 link = rd32(sp);
        u32 m2 = rd32(r7 + 8u);
        u32 b;

        r13 = rd32(r7 + 0x18u);
        wr32(link, m2);
        wr32(r7 + 4u, 0u);
        wr32(e + 0x38cu, rd32(e + 0x38cu) - 1u);

        b = rd32(gaddr);
        wr32(b + 0x13cu, rd32(b + 0x13cu) - 1u);

        r6 = rd32(rd32(gaddr) + 0x134u);
        r5 = r7;
        if (!(r6 != 0u && r5 >= r6)) {
            wr32(rd32(gaddr) + 0x134u, r5);
        }
    }

    /* bsr 0x8c033be8: only r4 is an argument the callee reads. */
    args.r[0] = r4;
    (void)tc_call(0x8c033be8u, &args);
    return r13;
}
