#include "game.h"

/* Inverts a rigid transform: negates the translation column, transposes the
   rotation part of xmtrx, and writes the result back to the xf bank. */
void Xmtrx_InvertRigid(void)
{
    /* Load the translation (xf12..xf15) into fr0..fr3 in double-size mode. */
    sh4_fschg();
    sh4_set_fr(0, sh4_xf(12));
    sh4_set_fr(1, sh4_xf(13));
    sh4_set_fr(2, sh4_xf(14));
    sh4_set_fr(3, sh4_xf(15));
    sh4_fschg();

    sh4_set_fr(0, -sh4_fr(0));
    sh4_set_fr(1, -sh4_fr(1));
    Xmtrx_TransposeRotation();
    sh4_set_fr(2, -sh4_fr(2));
    sh4_set_fr(3, 0.0f);

    /* Multiply the negated translation by the transposed rotation. */
    sh4_ftrv_fv(0);

    /* Store the result back into xf12..xf15. */
    sh4_fschg();
    sh4_set_xf(12, sh4_fr(0));
    sh4_set_xf(13, sh4_fr(1));
    sh4_set_xf(14, sh4_fr(2));
    sh4_set_xf(15, sh4_fr(3));
    sh4_fschg();
}
