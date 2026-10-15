#include "tc_rt.h"

void fn_8c04bd8a(s32 param_2)
{
    TcArgs args = { { 0x8c0fd58cu, 0u, 0u, 0u }, { 0.0f } };
    u32 p;
    s32 r12;

    (void)tc_callf(0x8c061498u, &args);
    if (param_2 == 0) {
        wrf32(0x8c0df1b4u, 0.0f);
        wrf32(0x8c0df1b4u + 8u, 0.0f);
        wrf32(0x8c0df1b4u + 4u, 0.0f);
    } else {
        args.r[0] = 0x8c0df1b4u;
        args.r[1] = (u32)param_2;
        (void)tc_call(0x8c061bc8u, &args);
    }

    p = 0x8c0da3b4u;
    r12 = 128;
    do {
        args.r[0] = p;
        (void)tc_call(0x8c04bc1eu, &args);
        p += 156u;
        args.r[0] = p;
        (void)tc_call(0x8c04bc1eu, &args);
        p += 156u;
        r12 -= 2;
    } while (r12 > 0);

    (void)tc_call(0x8c04ab72u, &args);
}
