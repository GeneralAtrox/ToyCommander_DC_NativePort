#include "tc_rt.h"

u32 fn_8c048ad8(u32 param_1, s32 param_2, u32 param_3)
{
    u32 cur = param_3;
    u32 base = rd32(rd32(0x8c0c78a0u) + 336u);
    u32 r12 = rd32(base + ((u32)(param_2 - 1) << 2));
    u32 cur_addr = 0u;
    u32 aligned;
    s32 v;
    u32 t;
    u32 p;
    u32 k;
    u32 lo;
    u32 r2v;
    u32 r3v;
    TcArgs a;

    for (;;) {
        aligned = (cur + 1u) & 0xfffffffeu;
        v = (s32)(s16)rd16(aligned);
        cur = aligned + 2u;

        if (v == 0x107) {
            return 0u;
        }
        if (v == 0x108) {
            a.r[0] = cur_addr; a.r[1] = 0xfffffffeu; a.r[2] = param_3; a.r[3] = 0u;
            (void)tc_call(0x8c048914u, &a);
            continue;
        }
        if (v == 0x10b) {
            a.r[0] = cur_addr; a.r[1] = 0xfffffffeu; a.r[2] = param_3; a.r[3] = 0u;
            (void)tc_callf(0x8c0489a8u, &a);
            continue;
        }
        if (v == 0x109) {
            a.r[0] = cur_addr; a.r[1] = 0xfffffffeu; a.r[2] = param_3; a.r[3] = 0u;
            t = tc_call(0x8c048914u, &a);
            a.r[0] = t; a.r[1] = 0xfffffffeu; a.r[2] = param_3; a.r[3] = 0u;
            p = tc_call(0x8c018bd0u, &a);
            for (k = 0u; k < 6u; k++) {
                lo = k * 8u;
                r2v = rd32(p + lo + 4u);
                r3v = rd32(p + lo);
                wr32(param_1 + lo, r3v);
                wr32(param_1 + lo + 4u, r2v);
            }
            return cur;
        }
        if (v == 0x10a) {
            a.r[0] = cur_addr; a.r[1] = 0xfffffffeu; a.r[2] = param_3; a.r[3] = 0u;
            t = tc_call(0x8c048914u, &a);
            cur = t + r12;
            continue;
        }
        return 0u;
    }
}
