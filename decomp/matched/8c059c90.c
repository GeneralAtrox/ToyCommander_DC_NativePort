#include "tc_rt.h"

static u32 call_fnA(u32 r4, u32 r5)
{
    TcArgs args = {0};

    args.r[0] = r4;
    args.r[1] = r5;
    return tc_call(0x8c077ab2u, &args);
}

static u32 call_fnB(u32 r4, u32 r5, u32 r6, u32 r7, u32 s0, u32 s1)
{
    TcArgs args = {0};

    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    args.s[0] = s0;
    args.s[1] = s1;
    return tc_call(0x8c07cc22u, &args);
}

static void call_fnC(u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs args = {0};

    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    (void)tc_call(0x8c07ca3cu, &args);
}

static void call_fnD(u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs args = {0};

    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    (void)tc_call(0x8c0594c0u, &args);
}

void fn_8c059c90(u32 param_1, s32 param_2, s32 param_3, s32 param_4, s32 param_5)
{
    u32 p2 = (u32)param_2;
    u32 p3 = (u32)param_3;
    u32 p4 = (u32)param_4;
    u32 p5 = (u32)param_5;
    u32 ra;
    u32 x;
    u32 y;
    u32 id;
    u32 base;
    u32 k;
    u32 iv5;
    u32 flag;
    u32 q;
    f32 f2;
    f32 f3;

    ra = call_fnA(param_1, 0x70000008u);
    if (ra == 0u) {
        return;
    }

    x = p2;
    y = p3;
    flag = 0u;
    call_fnB(param_1, 0x70000010u, p2, p3, 3u, 1u);
    call_fnB(param_1, 0x7000000cu, p2 + 3u, p3, p4 - 3u, 1u);
    y = p3 + 1u;
    call_fnB(param_1, 0x70000011u, p2, y, 3u, 1u);

    iv5 = p2 + p4;
    id = iv5 - 1u;
    if ((rd32(ra + 0x59cu) & 0x40u) == 0u) {
        call_fnB(param_1, 0x7000000eu, id, y, 1u, 1u);
        id = id - 1u;
    }
    if (rd32(ra + 0x568u) != 0u) {
        call_fnB(param_1, 0x7000000bu, id, y, 1u, 1u);
        id = id - 1u;
    }
    if ((rd32(ra + 0x59cu) & 0x100u) != 0u) {
        id = id - 1u;
        call_fnB(param_1, 0x70000012u, id, y, 2u, 1u);
        id = id - 1u;
    }
    id = id - p2 - 2u;
    call_fnB(param_1, 0x7000000du, p2 + 3u, y, id, 1u);
    y = y + 1u;
    if (rd32(ra + 0x568u) != 0u) {
        call_fnC(rd32(ra + 0x554u), p4 - 5u, 3u, 1u);
    }

    if ((rd32(ra + 0x59cu) & 0x10u) == 0u) {
        base = 0x70000013u;
        do {
            for (k = 0u; k < 4u; k = k + 1u) {
                id = base + k;
                if (call_fnB(param_1, id, x, y, 1u, 1u) != 0u) {
                    x = x + 1u;
                    flag = 0u;
                    if ((s32)x >= (s32)iv5 && (s32)id < 0x7000002c) {
                        x = 0u;
                        flag = 1u;
                        y = y + 1u;
                    }
                }
            }
            base = base + 4u;
        } while ((s32)base < 0x70000029);
        id = base;

        if ((s32)id < 0x7000002d) {
            do {
                if (call_fnB(param_1, id, x, y, 1u, 1u) != 0u) {
                    x = x + 1u;
                    flag = 0u;
                    if ((s32)x >= (s32)iv5 && (s32)id < 0x7000002c) {
                        x = 0u;
                        flag = 1u;
                        y = y + 1u;
                    }
                }
                id = id + 1u;
            } while ((s32)id < 0x7000002d);
        }
        if (flag == 0u) {
            y = y + 1u;
        }
    }

    wr32(ra + 0x57cu, y);
    f2 = rdf32(ra + 0x574u);
    f3 = (f32)param_4;
    f3 = f3 / f2;
    q = (u32)sh4_ftrc(f3);
    wr32(ra + 0x570u, q);
    call_fnD(ra, p2, p4, p3 + p5 - y - 1u);
    call_fnB(param_1, 0x7000000fu, p2, p3 + p5 - 1u, p4, 1u);
}
