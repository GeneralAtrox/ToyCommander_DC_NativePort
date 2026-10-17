#include "tc_rt.h"

/* Calls 0x8c081b74 with r0 = r0v, r1 = r1v (the only compared argument registers). */
static u32 call_8c081b74(u32 r4v, u32 r5v, u32 r6v, u32 r7v, u32 r0v, u32 r1v, u32 r2v)
{
    TcArgs a = { { r4v, r5v, r6v, r7v },
                 { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                 { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
                 { r0v, r1v, r2v, 0x8c081b74u } };
    return tc_call(0x8c081b74u, &a);
}

void fn_8c09b080(s32 param_1, s32 param_2, s32 param_3, s32 param_4, s32 param_5, u32 param_r7)
{
    u32 base = (u32)param_1;
    u32 idx = (u32)param_2;
    u32 p3x4 = (u32)param_3 << 2;
    u32 p4 = (u32)param_4;
    u32 p5 = (u32)param_5;
    u32 n;
    u32 puVar5;
    u32 uVar4;
    u32 uVar3;
    u32 i;
    u32 r2v;
    u32 c;
    s32 old;

    /* mov.l r6,@r15 : local at entry sp - 24 */
    wr32(0x8cffdfe8u, p3x4);

    n = rd32(base + 0x2a0u);
    puVar5 = (n == 8u) ? 0x8c09ce6cu : 0x8c09cebcu;

    old = (s32)rd32(base + 0x1090u);
    if (param_4 < old) {
        wr32(base + 0x1090u, p4);
    }

    old = (s32)rd32(base + 0x1094u);
    if (param_5 < old) {
        wr32(base + 0x1094u, p5);
    }

    uVar4 = rd32(0x8c0a3cccu + (p4 << 4) + p3x4);
    uVar3 = rd32(0x8c0a3d0cu + p3x4);

    r2v = 0u;
    n = rd32(base + 0x2a0u);
    if (n != 0u) {
        i = 0u;
        do {
            c = call_8c081b74(base, idx, i, param_r7, param_r7, i, r2v);
            if (c == 0u) {
                c = call_8c081b74(base, idx, i, param_r7, p5, i, r2v);
                if (c == 0u) {
                    wr32(rd32(base + 0x1080u) + (idx << 2), uVar4);
                } else {
                    r2v = idx << 2;
                    wr32(rd32(base + 0x1080u) + (idx << 2), uVar3);
                }
            } else {
                r2v = idx << 2;
                wr32(rd32(base + 0x1080u) + (idx << 2), puVar5);
            }
            i = i + 1u;
            idx = idx + (u32)rd8(base + 0x59u) + 1u;
            n = rd32(base + 0x2a0u);
        } while (i < n);
    }
}
