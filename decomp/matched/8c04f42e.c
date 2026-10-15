#include "tc_rt.h"

void fn_8c04f42e(void)
{
    TcArgs args = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r7;
    f32 fr1;
    f32 fr3;
    f32 fr4;

    (void)tc_call(0x8c04f380, &args);

    /* 0x8c0a76b4 is the flag global. */
    if (rd32(0x8c0a76b4) == 0) {
        r1 = rd32(0x8c0a76c0);
        r2 = rd32(0x8c0a76b8);
        r1 = r1 - r2;
        r4 = 0x8c0a76c8;
        wr32(r4, r1);

        fr3 = (f32)(s32)r1;
        fr4 = fr3;
        if (0.0f > fr3) {
            fr1 = rdf32(0x8c04f4c4);
            fr3 = fr4 + fr1;
        } else {
            fr3 = fr4;
        }
        wrf32(0x8c0a76cc, fr3);

        r3 = rd32(r4);
        r7 = 0x8c0a76c4;
        r1 = rd32(r7);
        r1 = r1 + r3;
        wr32(r7, r1);
    }

    r2 = rd32(0x8c0a76c0);
    wr32(0x8c0a76b8, r2);
}
