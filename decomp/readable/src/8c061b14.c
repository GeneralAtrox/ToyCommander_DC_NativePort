#include "game.h"

/* Loads a scale vector into the back FPU bank (x in fr10, y in fr5, z in fr0), clears the
 * other scale slots to zero, then hands off to Xmtrx_FinishLoad. */
void Xmtrx_LoadScaleXyz(const Vec3 *scale)
{
    sh4_frchg();
    sh4_set_fr(10, scale->x);
    sh4_set_fr(5, scale->y);
    sh4_set_fr(0, scale->z);
    sh4_set_fr(6, 0.0f);
    sh4_set_fr(2, 0.0f);
    sh4_set_fr(9, 0.0f);
    sh4_set_fr(1, 0.0f);
    sh4_set_fr(8, 0.0f);
    sh4_set_fr(4, 0.0f);

    Xmtrx_FinishLoad();

    /* callers find r4 left pointing at scale->z */
    sh4_set_r(4, (u32)(uintptr_t)&scale->z);
}
