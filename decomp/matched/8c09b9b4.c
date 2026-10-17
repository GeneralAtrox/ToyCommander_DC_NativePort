#include "tc_rt.h"

static u32 call_b3b0(u32 r4, u32 r5)
{
    TcArgs a = {{r4, r5, 0u, 0u}, {0}, {0}, {0}};
    return tc_call(0x8c09b3b0u, &a);
}

static u32 call_b366(u32 r4)
{
    TcArgs a = {{r4, 0u, 0u, 0u}, {0}, {0}, {0}};
    return tc_call(0x8c09b366u, &a);
}

u32 fn_8c09b9b4(s32 param_1)
{
    u32 r14 = (u32)param_1;
    u32 r10 = 0xa0000102u;
    u32 r0;
    u32 x, y, r2, r3, r4, r8, r11, r12;
    s32 t;

    r0 = call_b3b0(r14, r10);
    if (!((s32)r0 > 0)) {
        return 0u;
    }
    for (;;) {
        x = rd32(r14 + 0x1044u);
        wr32(r14 + 0x1044u, x + 1u);
        r2 = r14 + 0x10f8u;
        y = rd32(r14 + 0x10fcu);
        wr32(r14 + 0x10fcu, y + 1u);
        r3 = y & 3u;
        r2 = r2 + r3;
        r4 = (u32)(s32)(s8)rd8(x);
        r12 = rd32(r14 + 0x1044u);
        r3 = (u32)(s32)(s8)rd8(r2);
        r12 = r12 + 1u;
        wr32(r14 + 0x1044u, r12);
        r4 = r4 ^ r3;
        r4 = r4 & 0xffu;
        r12 = r12 - 1u;
        r2 = r14 + 0x10f8u;
        r3 = rd32(r14 + 0x10fcu);
        r3 = r3 + 1u;
        wr32(r14 + 0x10fcu, r3);
        r3 = r3 - 1u;
        r3 = r3 & 3u;
        r2 = r2 + r3;
        r11 = r4;
        r12 = (u32)(s32)(s8)rd8(r12);
        r3 = (u32)(s32)(s8)rd8(r2);
        r11 = r11 << 8;
        r12 = r12 ^ r3;
        r3 = r14 + 0x60u;
        r12 = r12 & 0xffu;
        r11 = r11 + r3;
        for (;;) {
            t = ((s32)r12 > 0) ? 1 : 0;
            r12 = r12 - 1u;
            if (t == 0) {
                break;
            }
            r8 = r11;
            r11 = r11 + 2u;
            r0 = call_b366(r14);
            wr16(r8, (u16)r0);
        }
        r0 = call_b3b0(r14, r10);
        if (!((s32)r0 > 0)) {
            break;
        }
    }
    return 0u;
}
