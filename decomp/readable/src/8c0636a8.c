#include "game.h"

/* Clears the sign bit of a float, leaving its bits otherwise untouched. */
static f32 abs_bits(f32 value)
{
    union {
        f32 f;
        u32 u;
    } v;

    v.f = value;
    v.u &= 0x7fffffffu;
    return v.f;
}

/* Replaces the vector accumulator components fr12..fr14 with their absolute values. */
void VecAcc_Abs(void)
{
    sh4_set_fr(13, abs_bits(sh4_fr(13)));
    sh4_set_fr(14, abs_bits(sh4_fr(14)));
    sh4_set_fr(12, abs_bits(sh4_fr(12)));
}
