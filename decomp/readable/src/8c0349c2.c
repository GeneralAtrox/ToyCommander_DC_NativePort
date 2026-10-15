#include "game.h"

/* Returns its second float argument in fr0; the first one is ignored. */
void Math_PassSecondF32(f32 unused_fr4, f32 x)
{
    (void)unused_fr4;
    sh4_set_fr(0, x);
}
