#include "tc_rt.h"

static TcArgs make_args(u32 r4, u32 r5)
{
    TcArgs a;
    u32 i;

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = 0;
    a.r[3] = 0;
    for (i = 0; i < 8; i++) {
        a.fr[i] = 0.0f;
        a.s[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        a.rlo[i] = 0;
    }
    return a;
}

void fn_8c07adb6(u32 param_1)
{
    u32 r13;
    u32 r12;
    u32 r11;
    u32 r0;
    TcArgs a;

    r13 = param_1;
    if (r13 == 0) {
        return;
    }

    /* bsr 0x8c07adb6 with r4 = @r13 (self-recursion) */
    fn_8c07adb6(rd32(r13));

    /* bsr 0x8c07acd8 with r4 = r13 */
    a = make_args(r13, 0);
    r0 = tc_call(0x8c07acd8u, &a);
    if (r0 == 0) {
        return;
    }

    r12 = rd32(r13 + 4);
    r11 = rd32(r13 + 0x20);
    if ((s32)r12 <= 0) {
        return;
    }

    do {
        /* bsr 0x8c07ad3c with r4 = r13, r5 = r11 */
        a = make_args(r13, r11);
        tc_call(0x8c07ad3c, &a);
        r12 = r12 - 1;
        r11 = r11 + 0x54;
    } while ((s32)r12 > 0);
}
