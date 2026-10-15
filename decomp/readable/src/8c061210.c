#include "game.h"

/* Crosses the vector at v with the VecAcc_* accumulator and returns the result. */
f32 VecAcc_Cross(const Vec3 *v)
{
    return VecAcc_CrossXyz(v->x, v->y, v->z);
}
