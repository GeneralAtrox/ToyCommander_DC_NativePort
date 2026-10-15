#include "game.h"

/* Stores the vector accumulator inputs in the FPU registers the callers read them from. */
void VecAcc_Set(f32 x, f32 y, f32 z)
{
    sh4_set_fr(13, y);
    sh4_set_fr(14, x);
    sh4_set_fr(12, z);
}
