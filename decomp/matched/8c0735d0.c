#include "tc_rt.h"

/* Calls a guest function with r4 = a0, r5 = a1, and stack words s0 (@(0,r15)) and s1 (@(4,r15)). */
static u32 call_ex(u32 target, u32 a0, u32 a1, u32 s0, u32 s1)
{
    TcArgs a;
    u32 i;

    a.r[0] = a0;
    a.r[1] = a1;
    a.r[2] = 0u;
    a.r[3] = 0u;
    for (i = 0u; i < 8u; i++) {
        a.fr[i] = 0.0f;
        a.s[i] = 0u;
    }
    a.s[0] = s0;
    a.s[1] = s1;
    for (i = 0u; i < 4u; i++) {
        a.rlo[i] = 0u;
    }
    return tc_call(target, &a);
}

u32 fn_8c0735d0(s32 param_1, u32 param_2, s32 param_3)
{
    u32 p = param_2;
    u32 frame = 0x8cffdfe0u; /* r15 after the prologue: 0x8cffe000 - 0x20 */
    u32 r6 = 0u;
    u32 r7;
    u32 r9;
    u32 r11;
    u32 r12;
    u32 ptr;

    wr32(frame + 4u, (u32)param_3);
    wr32(0x8c0dfb50u, 0u);
    wr32(p + 0x20u, 0u);
    wr32(p + 0x1cu, 0u);
    wr32(p + 0x18u, 0u);

    if (rd32(0x8c0fce00u) == 0u) {
        r11 = call_ex(0x8c04ead0u, (u32)param_1, p, 0u, 0u);
    } else {
        r11 = (u32)param_1;
    }
    if (r11 == 0u) {
        return 0u;
    }

    r12 = call_ex(0x8c092220u, r11, p, 0u, 0u);
    if (r12 != 0u) {
        return r12;
    }

    r12 = call_ex(0x8c090b1cu, r11, p, 0u, 0u);
    if (r12 == 0u) {
        r12 = call_ex(0x8c0905f0u, r11, p, 0u, 0u);
    }
    if (rd32(0x8c0fce00u) == 0u) {
        (void)call_ex(0x8c04f102u, r11, p, 0u, 0u);
    }
    if (r12 == 0u) {
        if (rd32(0x8c0dfb50u) == 0u) {
            wr32(0x8c0dfb50u, 9u);
            wr32(frame - 4u, 0x8c0a2744u);
            wr32(frame - 8u, 0x8c0a2728u);
            (void)call_ex(0x8c06829cu, 0x8c0dfb54u, p, 0x8c0a2728u, 0x8c0a2744u);
        }
        return 0u;
    }

    if (rd32(p + 0x20u) != 0u) {
        return r12;
    }

    r11 = 0u;
    wr32(frame, 0u);
    r7 = rd32(p) * rd32(p + 4u);
    ptr = r12;
    if (r7 != 0u) {
        do {
            r9 = rd32(ptr) & 0xff000000u;
            if (r9 == 0u) {
                r11 = 1u;
            } else if (r9 == 0xff000000u) {
                r6 = 1u;
            } else {
                wr32(frame, 1u);
                break;
            }
            r7 = r7 - 1u;
            ptr = ptr + 4u;
        } while (r7 != 0u);
    }

    if (rd32(frame) != 0u) {
        r6 = 1u;
        r11 = 1u;
    }

    if (rd32(frame + 4u) != 0u) {
        r9 = rd32(p) * rd32(p + 4u);
        if (r9 != 0u) {
            ptr = r12;
            do {
                u32 v;
                v = rd32(ptr) & 0x00ffffffu;
                if (v == 0u) {
                    wr32(ptr, 0u);
                } else if (r6 == 0u) {
                    wr32(ptr, v | 0xff000000u);
                }
                r9 = r9 - 1u;
                ptr = ptr + 4u;
            } while (r9 != 0u);
        }
        r6 = 1u;
        r11 = 1u;
    }

    if (rd32(frame) == 0u) {
        if (r11 != 0u && r6 != 0u) {
            wr32(p + 8u, 1u);
        } else {
            wr32(p + 8u, 0u);
        }
    }
    return r12;
}
