#include "tc_rt.h"

static u32 call_r4(u32 target, u32 a0)
{
    TcArgs a = { { a0, 0u, 0u, 0u }, { 0 }, { 0 }, { 0 } };
    return tc_call(target, &a);
}

static u32 call_r45(u32 target, u32 a0, u32 a1)
{
    TcArgs a = { { a0, a1, 0u, 0u }, { 0 }, { 0 }, { 0 } };
    return tc_call(target, &a);
}

u32 fn_8c09bfb6(s32 param_1)
{
    u32 r14 = (u32)param_1;
    u32 sp = 0x8cffdfecu;
    u32 r13;
    u32 r0;
    u32 r4;
    u32 r6;
    u32 r12;
    u32 base;
    u32 addr;
    u32 p;
    s32 n;
    u32 b;

    r13 = call_r45(0x8c09b3b0u, r14, 0xa0000105u);
    if ((s32)r13 >= 0) {
        goto L_c012;
    }

    r13 = call_r45(0x8c09b3b0u, r14, 0xa000010au);
    if ((s32)r13 < 0) {
        return 0xffffffffu;
    }
    if (r13 == 0u) {
        return 0u;
    }

    p = rd32(r14 + 0x1044u);
    wr32(r14 + 0x1044u, p + 1u);
    wr8(r14 + 0x5du, rd8(p));
    r0 = call_r4(0x8c09b220u, r14);
    wr16(r14 + 0x5eu, (u16)r0);
    call_r4(0x8c09b69au, r14);

L_c012:
    if (r13 == 0u) {
        return 0u;
    }
    call_r4(0x8c09b220u, r14);
    r0 = call_r4(0x8c09b220u, r14);
    wr16(sp, (u16)r0);

    p = rd32(r14 + 0x1044u);
    wr32(r14 + 0x1044u, p + 1u);
    wr32(r14 + 0x2a4u, r14 + 0x844u + 0x400u);

    r6 = 0x80u;
    r12 = 0x100u;

L_c03a:
    p = rd32(r14 + 0x1044u);
    wr32(r14 + 0x1044u, p + 1u);
    n = (s8)rd8(p);
    r4 = 0u;
    if (n > 0) {
        do {
            addr = r14 + 0x844u + (r6 << 3) + r4;
            p = rd32(r14 + 0x1044u);
            wr32(r14 + 0x1044u, p + 1u);
            wr8(addr, (u8)(rd8(p) << 1));
            r4 = r4 + 1u;
        } while ((s32)r4 < n);
    }

    base = r14 + 0x844u + (r6 << 3);
    addr = base + r4 - 1u;
    b = (u32)rd8(addr) | 1u;
    r6 = r6 + 1u;
    wr8(addr, (u8)b);
    if ((s32)r6 < (s32)r12) {
        goto L_c03a;
    }

    r12 = (u32)((s32)(s16)rd16(sp) - 0x80);
    if (!((s32)r12 > 0)) {
        return 0u;
    }
    r6 = 0u;

L_c0a0:
    p = rd32(r14 + 0x1044u);
    wr32(r14 + 0x1044u, p + 1u);
    n = (s8)rd8(p);
    r4 = 0u;
    if (n > 0) {
        do {
            addr = r14 + 0x844u + (r6 << 3) + r4;
            p = rd32(r14 + 0x1044u);
            wr32(r14 + 0x1044u, p + 1u);
            wr8(addr, (u8)(rd8(p) << 1));
            r4 = r4 + 1u;
        } while ((s32)r4 < n);
    }

    base = r14 + 0x844u + (r6 << 3);
    addr = base + r4 - 1u;
    b = (u32)rd8(addr) | 1u;
    r6 = r6 + 1u;
    wr8(addr, (u8)b);
    if ((s32)r6 < (s32)r12) {
        goto L_c0a0;
    }

    return 0u;
}
