#include "tc_rt.h"

void fn_8c018f42(void)
{
    u32 g1;
    u32 g2;
    u32 g3;
    f32 slot;
    f32 fr2;
    f32 fr3;
    TcArgs args = { { 0, 0x8c0a410c, 0x8c0a4120, 0 }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };

    g1 = rd32(0x8c0a5ff8);
    g2 = rd32(0x8c0a410c);
    if (g1 == 0) {
        if (g2 == 0) {
            return;
        }
        wr32(0x8c0a410c, 0);
        fr3 = 1.0f;
        wrf32(0x8c0a4120, fr3);
        fr2 = rdf32(0x8c018fb0);
        slot = fr2;
    } else {
        if (g2 == 1) {
            return;
        }
        wr32(0x8c0a410c, 1);
        fr2 = rdf32(0x8c01907c);
        wrf32(0x8c0a4120, fr2);
        slot = fr2;
    }

    /* The original keeps the value in the stack slot [r15]; it is only read back below. */
    args.r[0] = g2;
    args.fr[0] = slot;
    tc_call(0x8c03d6ba, &args);

    fr3 = slot;
    fr2 = rdf32(0x8c0c766c);
    fr2 = fr2 * fr3;
    wrf32(0x8c0c766c, fr2);
    g3 = rd32(0x8c0a4110);
    if ((g3 & 8u) == 0) {
        return;
    }
    fr2 = rdf32(0x8c0c7408);
    fr2 = fr2 * fr3;
    wrf32(0x8c0c7408, fr2);
}
