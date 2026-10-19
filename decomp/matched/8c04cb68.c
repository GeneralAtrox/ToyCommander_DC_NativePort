#include "tc_rt.h"

u32 fn_8c04cb68(u32 param_1, u32 param_2)
{
    /* r15 after the prologue: entry 0x8cffe000, 7 pushes (28 bytes), 256-byte frame. */
    u32 frame = 0x8cffdee4u;
    u32 r13 = param_2;
    u32 r11;
    u32 p;
    u8 c;
    TcArgs a = { { 0, 0, 0, 0 },
                 { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                 { 0, 0, 0, 0, 0, 0, 0, 0 },
                 { 0, 0, 0, 0 } };

    if (param_1 == 0u) {
        return 0u;
    }
    if (rd8(param_1) == 0) {
        return 0u;
    }

    /* mov.l r10,@-r15 : push 0x8c0df504 as stack argument s0 */
    wr32(frame - 4u, 0x8c0df504u);
    a.r[0] = param_1;
    a.r[1] = 0u;
    a.r[2] = 0u;
    a.r[3] = 0u;
    a.s[0] = 0x8c0df504u;
    (void)tc_call(0x8c04cc28u, &a);

    if (r13 == 0u) {
        return 0x8c0df504u;
    }
    if (rd8(r13) == 0) {
        return 0x8c0df504u;
    }

    a.r[0] = r13;
    a.r[1] = frame;
    r11 = tc_call(0x8c04cb24u, &a);
    if (r11 == 0u) {
        return 0u;
    }

    for (;;) {
        a.r[0] = frame;
        a.r[1] = 0x8c0a0218u;
        if (tc_call(0x8c04f7b0u, &a) == 0u) {
            return 0x8c0df504u;
        }

        p = frame;
        for (;;) {
            c = rd8(p);
            if (c == 0 || c == 0x2eu) {
                break;
            }
            p = p + 1u;
        }

        if (rd8(p) != 0) {
            a.r[0] = p;
            a.r[1] = 0x8c0df504u;
            if (tc_call(0x8c04f7b0u, &a) == 0u) {
                a.r[0] = p;
                a.r[1] = 0x8c0df504u;
                a.rlo[0] = 0x8c0df504u;
                a.rlo[1] = p;
                (void)tc_call(0x8c067e88u, &a);
                return 0x8c0df504u;
            }
        }

        a.r[0] = r11;
        a.r[1] = frame;
        r11 = tc_call(0x8c04cb24u, &a);
        if (r11 == 0u) {
            return 0u;
        }
    }
}
