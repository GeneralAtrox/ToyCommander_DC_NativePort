#include "game.h"

/* Builds the forward basis into out, then transposes it in place. */
void Mat3_FromForwardTransposed(Mat3 *out, const Vec3 *forward)
{
    Mat3_FromForward(out, forward, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, sh4_fr(9), 0.0f, sh4_fr(11));
    Mat3_Transpose(out, out);
}
