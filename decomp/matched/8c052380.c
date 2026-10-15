#include "tc_rt.h"

/* One call to an original function with r4 = arg; r5..r7 are not set by the original. */
static void call_r4(u32 target, u32 arg)
{
    TcArgs args = {{0, 0, 0, 0}, {0}, {0}, {0}};
    args.r[0] = arg;
    (void)tc_call(target, &args);
}

void fn_8c052380(u32 param_1)
{
    u32 r11 = param_1;
    u32 r2;
    u32 r10;
    u32 r12;
    u32 r13;

    if (r11 == 0) {
        r11 = 0x8c0fc35cu;
    }
    r2 = rd32(r11 + 4);
    if (r2 == 0) {
        return;
    }
    r13 = r2;
    if (rd32(r11 + 8) == 0xffffffffu) {
        r12 = rd32(r11);
        if ((s32)r12 > 0) {
            do {
                call_r4(0x8c056700u, rd32(r13));
                call_r4(0x8c0566dau, rd32(r13));
                r12 -= 1;
                r13 += 0x28;
            } while ((s32)r12 > 0);
        }
    } else {
        r10 = rd32(r11);
        if ((s32)r10 > 0) {
            do {
                r12 = rd32(r13);
                if (r12 != 0) {
                    if (rd32(0x8c0a7788u) == 2u) {
                        call_r4(0x8c058d26u, r12);
                    }
                    call_r4(0x8c04f102u, r12);
                }
                r10 -= 1;
                r13 += 0x28;
            } while ((s32)r10 > 0);
        }
    }
    wr32(r11, 0);
}
