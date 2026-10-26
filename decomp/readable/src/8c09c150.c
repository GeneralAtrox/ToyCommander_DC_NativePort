#include "game.h"

/* Forwards its argument to fn_8c09dcde. The callee may change r8..r14 and fr12..fr15, so they are
 * put back to the values they had on entry. */
void fn_8c09c150(u32 param_r4)
{
    u32 saved_r[7];
    f32 saved_fr[4];
    int i;

    for (i = 0; i < 7; i++) {
        saved_r[i] = sh4_r(8 + i);
    }
    for (i = 0; i < 4; i++) {
        saved_fr[i] = sh4_fr(12 + i);
    }
    fn_8c09dcde((s32)param_r4);
    for (i = 0; i < 7; i++) {
        sh4_set_r(8 + i, saved_r[i]);
    }
    for (i = 0; i < 4; i++) {
        sh4_set_fr(12 + i, saved_fr[i]);
    }
}
