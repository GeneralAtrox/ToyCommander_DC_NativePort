#include "tc_rt.h"

u32 fn_8c0498bc(s32 param_2)
{
    u32 r12;
    u32 g;
    s32 r10;
    u32 r11;
    u32 r2;
    TcArgs args;

    r12 = ((u32)param_2 + 3U) & 0xfffffffcU;
    g = rd32(0x8c0c78a0U);
    wr32(g + 0x158U, r12);
    r11 = rd32(g + 0x15cU);
    r10 = (s32)rd32(g + 0x154U);

    while (r10 > 0) {
        wr32(r12, 0U);
        wr32(r12 + 0x60U, r11);
        wr32(r12 + 0x4U, 7U);
        wr32(r12 + 0x8U, r12);
        wr32(r12 + 0x24U, 0U);
        wr32(r12 + 0x58U, 0x8c043bd4U);
        wr32(r12 + 0x5cU, 0x8c044340U);
        wrf32(r12 + 0x4cU, 0.0f);
        wrf32(r12 + 0x54U, 0.0f);
        wrf32(r12 + 0x50U, 0.0f);

        args.r[0] = r12 + 0x28U;
        args.r[1] = r12 + 0x4cU;
        args.r[2] = 0U;
        args.r[3] = 0U;
        args.fr[0] = 1.0f;
        args.fr[1] = 0.0f;
        args.fr[2] = 0.0f;
        args.fr[3] = 0.0f;
        args.fr[4] = 0.0f;
        args.fr[5] = 0.0f;
        args.fr[6] = 0.0f;
        args.fr[7] = 0.0f;
        (void)tc_call(0x8c0622f6U, &args);

        r2 = rd32(r11 + 0x8U);
        r12 += 0x64U;
        r10 -= 1;
        r11 += r2;
    }

    return r12;
}
