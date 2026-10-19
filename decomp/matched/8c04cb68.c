#include "tc_rt.h"

static TcArgs make_args(u32 r4, u32 r5, u32 r6, u32 r7, u32 s0)
{
    TcArgs a = { { r4, r5, r6, r7 }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { s0, 0u, 0u, 0u, 0u, 0u, 0u, 0u } };
    return a;
}

u32 fn_8c04cb68(u32 param_1, u32 param_2)
{
    /* r15 after the prologue: 0x8cffe000 - 7 saved registers (28 bytes) - 256 */
    u32 frame = 0x8cffdee4u;
    u32 r13 = param_2;
    u32 r11;
    u32 r0;
    u32 p;
    u32 b;
    TcArgs a;

    if (param_1 == 0 || rd8(param_1) == 0)
        return 0;

    /* stack argument s0 of 8c04cc28 */
    wr32(frame - 4, 0x8c0df504u);
    a = make_args(param_1, 0, 0, 0, 0x8c0df504u);
    tc_call(0x8c04cc28u, &a);

    if (r13 == 0 || rd8(r13) == 0)
        return 0x8c0df504u;

    a = make_args(r13, frame, 0, 0, 0);
    r11 = tc_call(0x8c04cb24u, &a);
    if (r11 == 0)
        return 0;

    for (;;) {
        a = make_args(frame, 0x8c0a0218u, 0, 0, 0);
        r0 = tc_call(0x8c04f7b0u, &a);
        if (r0 == 0)
            return 0x8c0df504u;

        /* scan to the first '.' or terminating NUL */
        p = frame;
        for (;;) {
            b = rd8(p);
            if (b == 0 || b == 0x2e)
                break;
            p++;
        }

        if (b != 0) {
            a = make_args(p, 0x8c0df504u, 0, 0, 0);
            r0 = tc_call(0x8c04f7b0u, &a);
            if (r0 == 0) {
                a = make_args(p, 0x8c0df504u, 0, 0, 0);
                a.rlo[0] = 0x8c0df504u; /* Shc_StrCpyUnaligned: r0 = dst, r1 = src (r13) */
                a.rlo[1] = p;
                tc_call(0x8c067e88u, &a);
                return 0x8c0df504u;
            }
        }

        a = make_args(r11, frame, 0, 0, 0);
        r11 = tc_call(0x8c04cb24u, &a);
        if (r11 == 0)
            return 0;
    }
}
