#include "tc_rt.h"

s32 fn_8c098a14(s32 param_1, s32 param_2, s32 param_3)
{
    u32 p = (u32)param_1;
    u32 r11 = 0u;
    u32 r13 = 0u;
    u32 idx;
    u32 t;
    u32 v;
    u32 cnt;
    u32 m74;
    u32 ret;
    u32 m;
    TcArgs a = {0};

    if (param_3 != -2) {
        u32 c = rd32(p + 0x178u);
        if ((s32)c >= param_3) {
            return 0;
        }
        wr32(p + 0x178u, c + 1u);
    }

    if (param_2 > 0) {
        /* tail call: bra 0x8c098388 with r4 = r14, r5 = param_2 */
        a.r[0] = p;
        a.r[1] = (u32)param_2;
        a.r[2] = (u32)param_3;
        return (s32)tc_call(0x8c098388u, &a);
    }

    a.r[0] = p;
    a.r[1] = 0u;
    a.r[2] = (u32)param_3;
    r11 = tc_call(0x8c098388u, &a);

    if ((s32)r11 < 0) {
        return (s32)r11;
    }
    if (rd32(p + 0x174u) == 0u) {
        return (s32)r11;
    }
    if (rd32(p + 0x17cu) != 0u) {
        return (s32)r11;
    }

    idx = rd32(p + 0x78u);
    t = rd32(p + 0x16cu);
    v = rd32(p + 0x7cu + (idx << 2));
    wr32(p + 0x16cu, t - v);
    idx = rd32(p + 0x78u);
    wr32(p + 0x7cu + (idx << 2), r11);
    wr32(p + 0x16cu, rd32(p + 0x16cu) + r11);
    cnt = rd32(p + 0x78u) + 1u;
    wr32(p + 0x78u, cnt);
    if ((s32)cnt >= (s32)rd32(p + 0x6cu)) {
        wr32(p + 0x78u, 0u);
    }
    if ((s32)rd32(p + 0x78u) >= 30) {
        wr32(p + 0x78u, 0u);
    }
    m74 = rd32(p + 0x74u) + 1u;
    wr32(p + 0x74u, m74);
    if ((s32)m74 > (s32)rd32(p + 0x6cu)) {
        t = rd32(p + 0x16cu);
        a.r[0] = p;
        a.r[1] = 0u;
        a.r[2] = (u32)param_3;
        a.r[3] = 0u;
        a.rlo[0] = rd32(p + 0x6cu);
        a.rlo[1] = 0x4b000u - t;
        a.rlo[2] = 0x8c067c64u;
        a.rlo[3] = 0x4b000u;
        ret = tc_call(0x8c067c64u, &a);

        m = rd32(p + 0x170u);
        wr32(p + 0x170u, m + ret);
        t = rd32(p + 0x174u);
        if ((s32)rd32(p + 0x170u) > (s32)t) {
            wr32(p + 0x170u, rd32(p + 0x174u));
        }
        if ((s32)rd32(p + 0x170u) > 0x800) {
            u32 x = rd32(p + 0x170u);
            a.r[0] = p;
            a.r[1] = x & 0xFFFFF800u;
            a.r[2] = (u32)param_3;
            r13 = tc_call(0x8c098388u, &a);
            if ((s32)r13 < 0) {
                return (s32)r13;
            }
            wr32(p + 0x170u, rd32(p + 0x170u) - r13);
        }
    }

    return (s32)(r11 + r13);
}
