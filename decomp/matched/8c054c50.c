#include "tc_rt.h"

u32 fn_8c054c50(u32 param_r5, u32 param_r4)
{
    TcArgs a = {0};
    u32 r12;
    u32 r13;
    u32 w;
    u32 ret;
    u8 b;
    f32 fr4;
    f32 fr8;
    f32 fr9;

    a.r[0] = param_r4;
    a.r[1] = 1;
    r12 = tc_call(0x8c05650e, &a);

    r13 = param_r5;
    if (param_r5 == 0) {
        r13 = 0x8c0fc490;
    }

    if (r12 == 0) {
        fr4 = rdf32(0x8c054dac);
        wr32(r13 + 0x24, 0);
        wrf32(r13 + 0x10, fr4);
        wrf32(r13 + 0x14, fr4);
        return 0;
    }

    fr9 = rdf32(r12 + 0x2c);
    fr8 = rdf32(r12 + 0x28);

    a.r[0] = r13;
    a.r[1] = r12;
    a.r[2] = 0xffffffff;
    a.fr[0] = 0.0f;
    a.fr[1] = 0.0f;
    a.fr[2] = 1.0f;
    a.fr[3] = 1.0f;
    a.fr[4] = fr8;
    a.fr[5] = fr9;
    a.fr[6] = 0.0f;
    a.fr[7] = 0.0f;
    tc_call(0x8c074a0c, &a);

    b = rd8(r13 + 0x2f);
    wr8(r13 + 0x2f, (u8)((b & 0x1f) | 0xe0));
    b = rd8(r13 + 0x31);
    wr8(r13 + 0x31, (u8)(b & 0x9f));
    w = rd32(r13 + 0x30);
    wr32(r13 + 0x30, w & 0xffefffff);

    if (rd32(0x8c0fc4d4) != 0) {
        return 1;
    }

    a.r[0] = 0x8c0fc4c8;
    a.r[1] = 0x10;
    a.r[2] = 5;
    ret = tc_call(0x8c06ec10, &a);
    if (ret != 0) {
        return 1;
    }
    return 0;
}
