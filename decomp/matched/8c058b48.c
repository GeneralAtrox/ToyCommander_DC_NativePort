#include "tc_rt.h"

u32 fn_8c058b48(s32 param_1, u32 param_r5)
{
    TcArgs a;
    TcArgs none = {0};
    u32 p = (u32)param_1;
    u32 r11 = 0;
    u32 r12;
    u32 ret;
    u32 g;
    s32 ftrc;
    f32 fr1;
    f32 fr2;
    f32 fr3;

    a.r[0] = p;
    a.r[1] = param_r5;
    a.r[2] = rd32(p + 0x34);
    r12 = tc_call(0x8c05881e, &a);
    if (r12 != 0) {
        do {
            ret = tc_call(0x8c04bfe0, &none);
        } while (ret != 0);

        fr3 = rdf32(p + 0x2c);
        fr2 = rdf32(p + 0x28);
        fr1 = 2147483648.0f;
        fr2 = fr2 * fr3;
        fr3 = 1.0f;
        fr3 = fr3 + fr3;
        fr2 = fr2 * fr3;
        if (!(fr1 > fr2)) {
            fr1 = fr1 + fr1;
            fr2 = fr2 - fr1;
        }
        ftrc = sh4_ftrc(fr2);

        a.r[0] = r12;
        a.r[1] = (u32)ftrc;
        tc_call(0x8c0611f0, &a);

        a.r[0] = p + 8;
        a.r[1] = r12;
        ret = tc_call(0x8c06d144, &a);
        if (ret == 0) {
            r11 = 1;
        }

        g = rd32(0x8c0fcf04);
        if (g != 0) {
            a.r[0] = g;
            tc_call(0x8c04f102, &a);
            wr32(0x8c0fcf04, 0);
        }
        g = rd32(0x8c0fcf08);
        if (g != 0) {
            a.r[0] = g;
            tc_call(0x8c04f102, &a);
        }
        wr32(0x8c0fcf08, r12);
    }
    return r11;
}
