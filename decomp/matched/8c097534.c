#include "tc_rt.h"

static TcArgs args4(u32 a0, u32 a1, u32 a2, u32 a3)
{
    TcArgs a = {
        {a0, a1, a2, a3},
        {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
        {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u},
        {0u, 0u, 0u, 0u}
    };
    return a;
}

s32 fn_8c097534(u32 param_1)
{
    u32 p;
    u32 sp0;
    u32 r13;
    u32 r12;
    u32 r7;
    u32 r3;
    u32 r2;
    u32 r0;
    u32 q;
    u32 t;
    u32 do5de;
    TcArgs a;

    p = param_1;
    sp0 = 0x8cffe000u - 36u;

    r13 = rd32(p + 444u);
    wr32(p + 436u, r13);
    if ((s32)r13 < 0) {
        wr32(p + 436u, 0u);
    }

    a = args4(rd32(p + 8u), 0u, 0u, 0u);
    q = tc_call(0x8c099302u, &a);
    r3 = rd32(p + 436u);
    r2 = rd32(q + 16u) - 1u;
    if ((s32)r3 >= (s32)r2) {
        return (s32)0xfffff836u;
    }

    a = args4(rd32(p + 8u), 0u, r13, 0u);
    r0 = tc_call(0x8c098c40u, &a);
    while ((r0 & 8u) == 0u) {
        r13 = r13 - 1u;
        if ((s32)r13 < 0) {
            return (s32)0xfffff836u;
        }
        a = args4(rd32(p + 8u), 0u, r13, 0u);
        r0 = tc_call(0x8c098c40u, &a);
    }

    r7 = rd32(p + 480u);
    if ((s32)r7 < 0) {
        t = rd32(p + 476u);
        r7 = t + (t << 1);
        if ((s32)r7 < 0) {
            r7 = r7 + 3u;
        }
        r7 = (u32)(((s32)r7) >> 2);
    }

    a = args4(rd32(p + 0u), rd32(p + 4u), r13, r7);
    tc_call(0x8c097deeu, &a);

    r3 = rd32(p + 16u);
    if (r3 == 0u) {
        a = args4(rd32(p + 0u), 0u, 0u, 0u);
        r0 = tc_call(0x8c09932au, &a);
        do5de = 1u;
        if (r0 != 6u) {
            a = args4(rd32(p + 0u), 0u, 0u, 0u);
            r0 = tc_call(0x8c09932au, &a);
            do5de = (r0 == 7u) ? 1u : 0u;
        }
        if (do5de != 0u) {
            a = args4(rd32(p + 8u), 0u, 0u, 0u);
            t = tc_call(0x8c099316u, &a);
            a = args4(t, 1u, 0u, 0u);
            tc_call(0x8c097114u, &a);
        }

        wr32(sp0 - 4u, 1u);
        a = args4(rd32(p + 8u), p + 132u, p + 124u, 1u);
        a.s[0] = 1u;
        r0 = tc_call(0x8c08edbcu, &a);
        wr32(p + 116u, r0);

        a = args4(rd32(p + 132u), 0u, 0u, 0u);
        r0 = tc_call(0x8c06de7cu, &a);
        wr32(p + 16u, r0);

        wr32(sp0 - 8u, 0u);
        a = args4(rd32(p + 8u), 0u, 0u, 2u);
        a.s[0] = 0u;
        tc_call(0x8c08edbcu, &a);

        wr32(sp0 - 12u, p + 168u);
        a = args4(rd32(p + 16u), sp0, sp0, p + 164u);
        a.s[0] = p + 168u;
        tc_call(0x8c06ddfeu, &a);
    }

    if ((s32)r13 < (s32)rd32(p + 436u)) {
        do {
            wr32(sp0 - 4u, 1u);
            a = args4(rd32(p + 8u), p + 132u, p + 124u, 1u);
            a.s[0] = 1u;
            r0 = tc_call(0x8c08edbcu, &a);
            wr32(p + 116u, r0);

            r3 = rd32(p + 116u);
            if ((s32)r3 < 0) {
                if (rd32(p + 116u) == 0xffffffffu) {
                    return (s32)0xfffff836u;
                }
                a = args4(rd32(p + 0u), rd32(p + 472u), 0xfffffffeu, 0u);
                r0 = tc_call(0x8c098a14u, &a);
                if ((s32)r0 < 0) {
                    return (s32)0xfffff83fu;
                }
            } else {
                r13 = r13 + 1u;
                a = args4(rd32(p + 16u), rd32(p + 132u), 0u, 0u);
                r0 = tc_call(0x8c06ddc0u, &a);
                r12 = ((s32)r0 >= 0) ? 1u : 0u;
                if ((s32)r0 >= 0) {
                    a = args4(rd32(p + 16u), 0u, 0u, 0u);
                    r12 = tc_call(0x8c06e032u, &a);
                }
                a = args4(rd32(p + 0u), rd32(p + 116u), 0u, 0u);
                tc_call(0x8c08ef34u, &a);
                wr32(p + 116u, 0xffffffffu);
                if ((s32)r12 < 0) {
                    if (r12 == 0xfffffffau) {
                        return (s32)0xfffff839u;
                    }
                    return (s32)0xfffff83eu;
                }
            }
        } while ((s32)r13 < (s32)rd32(p + 436u));
    }

    a = args4(p, 0u, 0u, 0u);
    t = rd32(p + 60u);
    q = tc_call(t, &a);
    if ((s32)q >= 0) {
        wr32(p + 116u, 0xffffffffu);
        return 0;
    }
    return (s32)q;
}
