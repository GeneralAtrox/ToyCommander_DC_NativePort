#include "game.h"

/* Loads the splat value into the three accumulator registers fr12..fr14. */
void VecAcc_Splat(f32 value)
{
    sh4_set_fr(13, value);
    sh4_set_fr(12, value);
    sh4_set_fr(14, value);
}
