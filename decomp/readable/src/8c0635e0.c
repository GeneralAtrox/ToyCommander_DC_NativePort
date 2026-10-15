#include "game.h"

/* Scales the three accumulator registers fr12..fr14 by 'scale'. */
void VecAcc_Scale(f32 scale)
{
    sh4_set_fr(13, sh4_fr(13) * scale);
    sh4_set_fr(14, sh4_fr(14) * scale);
    sh4_set_fr(12, sh4_fr(12) * scale);
}
