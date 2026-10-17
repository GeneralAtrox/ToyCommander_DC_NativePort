#include "tc_rt.h"

static u32 call_8c067d18(u32 r4v, u32 r5v, u32 r6v, u32 r7v, u32 r0v, u32 r1v, u32 r2v, u32 r3v)
{
    TcArgs a = {0};
    a.r[0] = r4v;
    a.r[1] = r5v;
    a.r[2] = r6v;
    a.r[3] = r7v;
    a.rlo[0] = r0v;
    a.rlo[1] = r1v;
    a.rlo[2] = r2v;
    a.rlo[3] = r3v;
    return tc_call(0x8c067d18u, &a);
}

s32 fn_8c098b7c(s32 param_1, s32 param_2)
{
    u32 p = (u32)param_1;
    s32 n = param_2;
    u32 r7 = 0u;
    u32 r12;
    u32 r14;
    u32 x;
    u32 y;
    u32 q;
    u32 r1;
    u32 r2v;
    u32 ret;
    u32 cnt;
    u32 k;

    q = rd32(p + 4u);
    r14 = rd32(q + 0x50u);
    r12 = rd32(q + 4u);
    x = rd32(q + 0x44u);
    y = rd32(x + 0x38u);

    if (n >= 0) {
        /* loop A: r13 = 0 .. n */
        cnt = 0u;
        do {
            if ((u32)rd8(y + 8u) == r12) {
                if (r14 == 0u) {
                    r7 += 1u;
                } else {
                    r1 = rd32(y + 4u);
                    ret = call_8c067d18(p, (u32)n, y, r7, r14, r1, 0u, 0x8c067d18u);
                    r7 += ret;
                }
            }
            cnt += 1u;
            y += 12u;
        } while (!((s32)cnt > n));
        r7 -= 1u;
    } else {
        /* r5 = r11 = 0 ; r11 = 2 */
        u32 r11 = 2u;
        r1 = rd32(x + 0x44u);
        k = 0u;
        if ((s32)r1 >= 0) {
            /* loop B: r5 = 0 .. *(x+0x44) */
            do {
                if ((u32)rd8(y + 8u) == r12) {
                    if (((u32)rd8(y + 9u) & r11) == 0u) {
                        break;
                    }
                    if (r14 == 0u) {
                        r7 += 1u;
                    } else {
                        r1 = rd32(y + 4u);
                        ret = call_8c067d18(p, k, y, r7, r14, r1, 0x8c067d18u, 0xffffffffu);
                        r7 += ret;
                    }
                }
                r2v = rd32(x + 0x44u);
                k += 1u;
                y += 12u;
            } while (!((s32)k > (s32)r2v));
        }
    }

    q = rd32(p + 4u);
    if (rd32(q) == 1u) {
        if ((u32)rd16(q + 0x2cu) != 1u) {
            r7 = r7 * (u32)rd16(q + 0x3eu);
        }
    }
    wr32(0x8c0b0238u, r7);
    return (s32)r7;
}
