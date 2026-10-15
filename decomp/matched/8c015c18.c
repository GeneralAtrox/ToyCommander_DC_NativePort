#include "tc_rt.h"

static f32 fabs_f32(f32 x)
{
    return x < 0.0f ? -x : x;
}

void fn_8c015c18(f32 param_fr4, f32 param_fr5, f32 param_fr6)
{
    TcArgs args = {{0}, {0}, {0}};
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr6;
    f32 fr8;
    f32 slot0;
    f32 slot4;
    f32 slot8;
    f32 slotc;
    f32 slot10;
    f32 slot14;

    slot0 = param_fr4;
    slot4 = param_fr5;
    fr6 = param_fr6;
    fr3 = rdf32(0x8c015d18u);
    slot14 = fr3;
    fr4 = rdf32(0x8c015d1cu);
    fr0 = slot14;
    fr3 = slot0;
    fr3 = fr0 * fr6 + fr3;
    slot8 = fr3;
    fr2 = slot4;
    fr2 = fr2 + fr4;
    slotc = fr2;

    (void)tc_call(0x8c014d20u, &args);

    fr3 = slot0;
    fr2 = slot8;
    fr1 = 1.0f;
    fr2 = fr2 - fr3;
    slot10 = fr2;
    fr2 = fabs_f32(fr2);
    if (fr2 > fr1) {
        fr8 = rdf32(0x8c015d14u);
        args.r[0] = 0xb000ff00u;
        args.fr[0] = fr3;
        args.fr[1] = slot4;
        args.fr[2] = slot8;
        args.fr[3] = slotc;
        args.fr[4] = fr8;
        (void)tc_call(0x8c0511a2u, &args);

        if (!(fabs_f32(slot10) > 1.0f)) {
            return;
        }
    } else {
        slot8 = fr3;
    }

    fr2 = slot0;
    fr3 = slot14;
    fr2 = fr2 + fr3;
    fr8 = rdf32(0x8c015d14u);
    args.r[0] = 0x90ff0000u;
    args.fr[0] = slot8;
    args.fr[1] = slot4;
    args.fr[2] = fr2;
    args.fr[3] = slotc;
    args.fr[4] = fr8;
    (void)tc_call(0x8c0511a2u, &args);
}
