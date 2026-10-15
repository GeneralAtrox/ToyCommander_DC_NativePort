#include "tc_rt.h"

u32 fn_8c020b30(u32 param_1, s32 param_2, u32 param_3)
{
    /* r15 is 0x8cffe000 at entry. The original pushes r13 and PR (4 + 4 bytes), then
     * allocates 0x3c bytes, so the frame base after the prologue is 0x8cffe000 - 0x44.
     * The values of the pushed r13 and PR are not visible from C and are not stored here.
     */
    u32 sp;
    u32 flags;
    u32 r13;
    u32 g1;
    u32 g2;
    u32 a;
    u32 e;
    u32 b;
    u32 c;
    u32 d;
    s32 p2;
    TcArgs args = {0};

    sp = 0x8cffe000u - 0x44u;
    wr32(sp, (u32)param_2);
    wr32(sp + 4u, param_3);

    if (param_2 == 0) {
        return 0;
    }

    flags = rd32(param_1);
    if ((flags & 2u) == 0) {
        if ((flags & 1u) == 0) {
            return 0;
        }
        r13 = param_1 + 8u;
    } else {
        r13 = param_1 + 0x30u;
    }

    g1 = rd32(0x8c0a72bcu);
    g2 = rd32(0x8c0c78a0u);
    a = rd32(g2 + 456u);
    e = rd32(a + ((g1 - 1u) << 2));
    b = rd32(e + 256u);
    c = rd32(b);
    if ((s32)c < 5) {
        return 0;
    }

    d = rd32(e + 264u);
    wr32(sp + 8u, d);
    args.r[0] = sp + 12u;
    args.r[1] = d;
    args.r[2] = rd32(r13 + 4u);
    (void)tc_call(0x8c0113b8u, &args);

    p2 = (s32)rd32(sp);
    g2 = rd32(0x8c0c78a0u);
    a = rd32(g2 + 456u);
    e = rd32(a + (((u32)p2 - 1u) << 2));
    b = rd32(e + 256u);
    c = rd32(b);
    if ((s32)c < 5) {
        return 0;
    }

    d = rd32(e + 264u);
    wr32(sp, d);
    args.r[0] = sp + 12u;
    args.r[1] = d + 0x24u;
    args.r[2] = rd32(sp + 4u);
    return tc_call(0x8c0423b4u, &args);
}
