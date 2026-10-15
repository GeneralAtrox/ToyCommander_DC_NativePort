#include "tc_rt.h"

s32 fn_8c03b266(s32 param_r4)
{
    /* r15 at entry is 0x8cffe000; 7 pushes and add #-0x14 leave the frame at 0x8cffdfd0 */
    u32 sp = 0x8cffdfd0u;
    u32 p = (u32)param_r4;
    u32 x = rd32(p + 0x10cu);
    u32 y = rd32(p + 0x108u);
    u32 a = rd32(x + 0x20cu);
    u32 cur;
    u32 idx;
    u32 e;
    u32 yb;
    u32 ys;
    u32 ret;
    u32 i;
    f32 f4;
    f32 f5;
    f32 f6;
    f32 f7;
    f32 f8;
    f32 f9;
    TcArgs args = {0};

    if (a == 0u) {
        return 0;
    }
    if (rd32(a + 8u) == 0u) {
        return 0;
    }

    wr32(sp + 4u, y);
    wr32(sp, 0u);
    cur = rd32(a + 0xcu);
    for (i = 0u; (s32)i < (s32)rd32(a + 8u); i++) {
        if (rd32(cur + 8u) != 0xffffffffu) {
            yb = rd32(y + 0x34u);
            idx = rd32(cur + 8u);
            if (idx < rd32(yb + 0x40u)) {
                e = rd32(y + 0x44u) + idx * 0x30u;
            } else {
                e = 0u;
            }
            if (e != 0u) {
                ys = rd32(sp + 4u);
                f7 = rdf32(e + 0x24u);
                f9 = rdf32(ys + 0x24u);
                f6 = rdf32(e + 0x28u);
                f8 = rdf32(ys + 0x28u);
                f4 = rdf32(e + 0x2cu);
                f5 = rdf32(ys + 0x2cu);
                f9 = f9 + f7;
                f8 = f8 + f6;
                f5 = f5 + f4;
                wrf32(sp + 0x10u, f5);
                wrf32(sp + 0xcu, f8);
                wrf32(sp + 8u, f9);

                args.r[0] = p;
                args.r[1] = sp + 8u;
                args.r[2] = e + 0x2cu;
                args.r[3] = sp + 8u;
                args.fr[0] = f4;
                args.fr[1] = f5;
                args.fr[2] = f6;
                args.fr[3] = f7;
                args.fr[4] = f8;
                args.fr[5] = f9;
                args.fr[6] = 0.0f;
                args.fr[7] = 0.0f;
                ret = tc_call(0x8c0470e8u, &args);
                ret = ret << (i & 0x1fu);
                wr32(sp, rd32(sp) + ret);
            }
        }
        cur += 0xcu;
    }

    return (s32)rd32(sp);
}
