#include "tc_rt.h"

void fn_8c0778f8(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5)
{
    TcArgs a;
    u32 r;

    /* stack frame locals: frame base 0x8cffdfec */
    wr32(0x8cffdfec, param_1);
    wr32(0x8cffdff0, param_2);
    wr32(0x8cffdff4, param_4);
    wr32(0x8cffdff8, param_3);

    a.r[0] = param_1;
    a.r[1] = param_2;
    a.r[2] = 0x10;
    a.r[3] = param_4;
    a.fr[0] = 0.0f;
    a.fr[1] = 0.0f;
    a.fr[2] = 0.0f;
    a.fr[3] = 0.0f;
    a.fr[4] = 0.0f;
    a.fr[5] = 0.0f;
    a.fr[6] = 0.0f;
    a.fr[7] = 0.0f;
    a.s[0] = 0;
    a.s[1] = 0;
    a.s[2] = 0;
    a.s[3] = 0;
    a.s[4] = 0;
    a.s[5] = 0;
    a.s[6] = 0;
    a.s[7] = 0;
    a.rlo[0] = 0;
    a.rlo[1] = 0;
    a.rlo[2] = 0;
    a.rlo[3] = 0;

    r = tc_call(0x8c0770b8, &a);
    if (r == 0) {
        a.r[2] = 0x800;
        r = tc_call(0x8c0770b8, &a);
    }

    if (r != 0) {
        wr32(r + 0x2c, param_3);
        if (rd32(r + 0x64) == 0x20) {
            wr32(r + 0x80, param_4);
            if (rd32(r + 0xb8) == 0x40) {
                wr32(r + 0xd4, param_5);
            }
        }
    }
}
