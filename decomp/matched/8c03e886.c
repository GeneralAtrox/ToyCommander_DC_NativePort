#include "tc_rt.h"

void fn_8c03e886(f32 param_fr5)
{
    u32 r4 = 0x8c0d5904;
    u32 r6 = 0;
    f32 fr3 = rdf32(0x8c0fcdfc);
    f32 fr5 = param_fr5 + fr3;
    sh4_set_fr(5, fr5);
    do {
        r6 += 4;
        (void)rd32(r4);
        r4 += 620;
        (void)rd32(r4);
        r4 += 620;
        (void)rd32(r4);
        r4 += 620;
        (void)rd32(r4);
        r4 += 620;
    } while ((s32)r6 < 4);
    sh4_set_fr(0, fr5);
}
