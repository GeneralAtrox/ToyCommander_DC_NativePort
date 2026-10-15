#include "tc_rt.h"

void fn_8c020e52(s32 param_1, s32 param_2)
{
    u32 gp;
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u32 e;
    u32 f;
    u32 r1;
    TcArgs args = {0};

    if (param_1 == 0) {
        return;
    }
    if (param_1 == -1) {
        param_1 = (s32)rd32(0x8c0a72bcu);
    }
    gp = rd32(0x8c0c78a0u);
    a = rd32(rd32(gp + 456u) + ((u32)param_1 - 1u) * 4u);
    b = rd32(rd32(a + 256u));
    if ((s32)b < 7 || (s32)b >= 9) {
        return;
    }
    if (param_2 == 0) {
        if ((rd32(a + 100u) & 0x400000u) == 0u) {
            return;
        }
        wr32(a + 144u, 0u);
        wr32(a + 148u, 0u);
        wr32(a + 100u, rd32(a + 100u) & 0xffbfffffu);
        return;
    }
    c = rd32(rd32(gp + 456u) + ((u32)param_2 - 1u) * 4u);
    d = rd32(rd32(c + 256u));
    if ((s32)d < 2) {
        return;
    }
    if ((rd32(a + 100u) & 0x400000u) != 0u) {
        e = rd32(a + 144u);
        if (e != 0u) {
            f = rd32(rd32(e + 256u));
            if ((f == 11u || f == 12u) && d == 10u) {
                args.r[0] = a;
                args.r[1] = (u32)param_2;
                r1 = tc_call(0x8c0104feu, &args);
                if (r1 != 0u) {
                    args.r[0] = r1 + 24u;
                    args.r[1] = 24u;
                    tc_call(0x8c04eed8u, &args);
                    wrf32(r1 + 44u, 1.0f);
                }
            }
        }
    }
    wr32(a + 144u, c);
    wr32(a + 148u, rd32(c + 264u));
    wr32(a + 100u, rd32(a + 100u) | 0x400000u);
}
