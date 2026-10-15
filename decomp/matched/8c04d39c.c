#include "tc_rt.h"

u32 fn_8c04d39c(u32 param_1)
{
    TcArgs args = {0};
    u32 r0;
    u32 r2;
    u32 r3;
    u32 r11;
    u32 r12;
    u32 r13;
    u32 q;
    u32 p;

    r12 = param_1;
    r13 = 0;
    r11 = tc_call(0x8c04d37c, &args);
    if ((s32)r11 <= 0) {
        goto LAB_8c04d428;
    }

    args.r[0] = 0x10c;
    r13 = tc_call(0x8c04f0cc, &args);
    if (r13 == 0) {
        return 0;
    }

    args.r[0] = r11 * 44u + 16u;
    r0 = tc_call(0x8c04f0cc, &args);
    wr32(r13 + 264, r0);
    r3 = rd32(r13 + 264);
    if (r3 == 0) {
        goto LAB_8c04d428;
    }

    wr32(r13, 0);
    args.rlo[0] = r13 + 8;
    args.rlo[1] = r12;
    tc_call(0x8c067e88, &args);

    args.r[0] = rd32(r13 + 264);
    args.r[1] = r11;
    r0 = tc_call(0x8c0b27e4, &args);
    r2 = r0;
    wr32(r13 + 4, r0);
    wr32(0x8cffdfec, r2);
    if (r2 == 0) {
        goto LAB_8c04d428;
    }

    args.r[0] = r12;
    args.r[1] = r2;
    r0 = tc_call(0x8c0b3092, &args);
    if (r0 != 0) {
        goto LAB_8c04d428;
    }

    q = 0x8c0df828;
    p = rd32(q);
    if (p != 0) {
        q = p;
        if (rd32(q) != 0) {
            do {
                q = rd32(q);
                r3 = rd32(q);
            } while (r3 != 0);
        }
    }
    wr32(q, r13);
    return r13;

LAB_8c04d428:
    if (r13 == 0) {
        return 0;
    }
    r3 = rd32(r13 + 264);
    if (r3 == 0) {
        goto LAB_8c04d43a;
    }
    args.r[0] = rd32(r13 + 264);
    tc_call(0x8c04f102, &args);

LAB_8c04d43a:
    args.r[0] = r13;
    tc_call(0x8c04f102, &args);
    return 0;
}
