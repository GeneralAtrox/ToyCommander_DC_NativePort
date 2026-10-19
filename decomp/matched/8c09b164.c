#include "tc_rt.h"

static u32 call_8c081b74(u32 r0v, u32 r1v, u32 r4v, u32 r5v, u32 r6v, u32 r7v)
{
    TcArgs a = {{r4v, r5v, r6v, r7v},
                {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                {0, 0, 0, 0, 0, 0, 0, 0},
                {r0v, r1v, 0, 0}};
    return tc_call(0x8c081b74u, &a);
}

void fn_8c09b164(s32 param_1, s32 param_2, s32 param_3, s32 param_4, u32 param_s1, u32 param_r7)
{
    u32 p1 = (u32)param_1;
    u32 p2 = (u32)param_2;
    u32 p3x4 = (u32)param_3 << 2;
    u32 p4x16 = (u32)param_4 << 4;
    u32 r13 = rd32(0x8c0a3d1cu + p4x16 + p3x4);
    u32 r12 = rd32(0x8c0a3d5cu + p3x4);
    u32 r14 = rd32(0x8c0a3d6cu + p3x4);
    u32 r3 = rd32(p1 + 0x2a0u);
    u32 i = 0;
    u32 tbl;
    u32 t;
    u8 b;

    if (r3 == 0) {
        return;
    }

    do {
        t = call_8c081b74(param_r7, i, p1, p2, i, param_r7);
        if (t == 0) {
            t = call_8c081b74(param_s1, i, p1, p2, i, param_r7);
            tbl = rd32(p1 + 0x1080u);
            if (t == 0) {
                wr32(tbl + (p2 << 2), r13);
            } else {
                wr32(tbl + (p2 << 2), r12);
            }
        } else {
            tbl = rd32(p1 + 0x1080u);
            wr32(tbl + (p2 << 2), r14);
        }
        i = i + 1;
        b = rd8(p1 + 0x59u);
        p2 = p2 + ((u32)b + 1u);
        r3 = rd32(p1 + 0x2a0u);
    } while (i < r3);
}
