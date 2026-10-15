#include "game.h"

/* Cross-style product of the vector (x, y, z) with the vector held in
 * FR12..FR14. Writes the three result components back to FR12..FR14 and
 * returns the z-term b * z. */
f32 VecAcc_CrossXyz(f32 x, f32 y, f32 z)
{
    f32 a = sh4_fr(12);
    f32 b = sh4_fr(13);
    f32 c = sh4_fr(14);
    f32 bz = b * z;
    f32 ax = a * x;
    f32 ay = a * y;
    f32 cy = c * y;
    f32 cz = c * z;
    f32 bx = x * b;
    f32 resultZ = bz - ay;
    f32 resultY = ax - cz;
    f32 resultX = cy - bx;

    sh4_set_fr(12, resultX);
    sh4_set_fr(13, resultY);
    sh4_set_fr(14, resultZ);
    return bz;
}
