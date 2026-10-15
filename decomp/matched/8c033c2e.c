#include "tc_rt.h"

u32 fn_8c033c2e(u32 param_1, u32 param_2)
{
    TcArgs args = { 0 };
    u32 base;
    u32 q;
    u32 cur;
    u32 slot;
    u32 best;
    u32 best_key;
    u32 best_slot;
    u32 cnt;
    u32 nxt;
    u32 last = 0u;
    u32 ret;
    u32 r5;
    u32 r6;
    u32 r7;

    base = rd32(0x8c0c78a0u);
    if (rd32(base + 316u) == 0u) {
        return 0xffffffffu;
    }
    q = rd32(rd32(base + 456u) + (param_1 - 1u) * 4u);
    if (rd32(q + 908u) == 0u) {
        return 0xffffffffu;
    }

    cnt = rd32(q + 908u);
    cur = rd32(base + 304u);
    slot = base + 304u;
    best = 0u;
    best_key = 0xffffffffu;
    best_slot = 0u;
    while (cur != 0u) {
        if (rd32(cur + 20u) == param_1) {
            if ((rd32(cur + 4u) & 2u) != 0u && rd32(cur) < best_key) {
                if (param_2 == 0xffffffffu || param_2 == 0u || rd32(cur + 16u) == param_2) {
                    best = cur;
                    best_slot = slot;
                    best_key = rd32(cur);
                }
            }
            cnt -= 1u;
            if (cnt == 0u) {
                break;
            }
        }
        slot = cur + 8u;
        cur = rd32(cur + 8u);
    }

    ret = 0xffffffffu;
    r5 = param_2;
    r6 = cur;
    r7 = 0u;
    if (best != 0u) {
        nxt = rd32(best + 8u);
        ret = rd32(best + 24u);
        wr32(best_slot, nxt);
        wr32(best + 4u, 0u);
        wr32(q + 908u, rd32(q + 908u) - 1u);
        wr32(rd32(0x8c0c78a0u) + 316u, rd32(rd32(0x8c0c78a0u) + 316u) - 1u);
        last = rd32(rd32(0x8c0c78a0u) + 308u);
        if (last == 0u || best < last) {
            wr32(rd32(0x8c0c78a0u) + 308u, best);
        }
        r5 = best;
        r6 = last;
        r7 = best;
    }

    args.r[0] = param_1;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    (void)tc_call(0x8c033be8u, &args);
    return ret;
}
