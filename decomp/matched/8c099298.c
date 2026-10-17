#include "tc_rt.h"

void fn_8c099298(u32 param_1)
{
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r4;

    /* 8c099298..8c0992b0: test the head of the list at [param_1+4]+0x5c */
    r3 = rd32(param_1 + 0x4);
    r2 = rd32(r3 + 0x5c);
    if (r2 == param_1) {
        /* 8c0992a8: [[param_1+4]+0x5c] = [param_1+8] */
        r3 = rd32(param_1 + 0x8);
        r1 = rd32(param_1 + 0x4);
        wr32(r1 + 0x5c, r3);
    } else {
        /* 8c0992b0..8c0992c8: unlink param_1 from the chain at offset 8 */
        r4 = rd32(rd32(param_1 + 0x4) + 0x5c);
        if (r4 != 0) {
            do {
                if (rd32(r4 + 0x8) == param_1) {
                    r1 = rd32(r4 + 0x8);
                    r3 = rd32(r1 + 0x8);
                    wr32(r4 + 0x8, r3);
                }
                r4 = rd32(r4 + 0x8);
            } while (r4 != 0);
        }
    }

    /* 8c0992ca: [[param_1+4]+0x60] = 0 */
    r3 = rd32(param_1 + 0x4);
    wr32(r3 + 0x60, 0);

    /* 8c0992d4..8c0992e0: global at 0x8c0b023c must be non-null with non-null [g+4] */
    r3 = rd32(0x8c0b023c);
    if (r3 != 0) {
        r3 = rd32(0x8c0b023c);
        r2 = rd32(r3 + 0x4);
        if (r2 != 0) {
            /* 8c0992e2: fn_8c08ed9a(param_1, 0, 0x18), then [param_1] = 0 */
            {
                TcArgs a = {0};
                a.r[0] = param_1;
                a.r[1] = 0;
                a.r[2] = 0x18;
                (void)tc_call(0x8c08ed9a, &a);
            }
            wr32(param_1, 0);
            return;
        }
    }

    /* 8c0992f2: tail call fn_8c04c1be(param_1) */
    {
        TcArgs b = {0};
        b.r[0] = param_1;
        (void)tc_call(0x8c04c1be, &b);
    }
    return;
}
