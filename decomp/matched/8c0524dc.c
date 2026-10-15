#include "tc_rt.h"

void fn_8c0524dc(u32 param_r4, f32 param_fr4)
{
    u32 sp = 0x8cffdfecu;
    u32 r11 = param_r4;
    u32 r12;
    u32 r13;
    u32 i;
    f32 fr2;
    f32 fr3;
    TcArgs args = {0};

    wrf32(sp, param_fr4);
    if (r11 == 0) {
        r11 = 0x8c0fc35cu;
    }
    fr3 = rdf32(sp);
    fr2 = rdf32(r11 + 0x10);
    if (fr2 == fr3) {
        return;
    }
    fr3 = rdf32(sp);
    wrf32(r11 + 0x10, fr3);
    if (rd32(r11 + 0x4) != 0) {
        if (rd32(r11 + 0x8) == 0xffffffffu || (s32)rd32(r11) > 0) {
            wrf32(r11 + 0x14, 0.0f);
        }
        r12 = rd32(r11);
        r13 = rd32(r11 + 0x4);
        if ((s32)r12 > 0) {
            do {
                args.r[0] = r13;
                args.fr[0] = rdf32(sp);
                for (i = 0; i < 8; i++) {
                    args.s[i] = rd32(sp + 4 * i);
                }
                (void)tc_call(0x8c052426u, &args);
                fr3 = rdf32(r11 + 0x14);
                fr2 = rdf32(r13 + 0x20);
                r12 = r12 - 1;
                if (fr2 > fr3) {
                    wrf32(r11 + 0x14, rdf32(r13 + 0x20));
                }
                r13 = r13 + 0x28;
            } while ((s32)r12 > 0);
        }
    }
    fr3 = rdf32(r11 + 0x10);
    fr2 = rdf32(r11 + 0x18);
    fr2 = fr2 * fr3;
    wrf32(r11 + 0x20, fr2);
    fr3 = rdf32(r11 + 0x10);
    fr2 = rdf32(r11 + 0x1c);
    fr2 = fr2 * fr3;
    wrf32(r11 + 0x24, fr2);
}
