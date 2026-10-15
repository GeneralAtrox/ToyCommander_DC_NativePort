#include "game.h"

/* Moves the transform by delta: adds delta to the position, leaves the rotation alone. */
void Transform_Translate(Transform *xf, const Vec3 *delta)
{
    xf->pos.x = xf->pos.x + delta->x;
    xf->pos.y = xf->pos.y + delta->y;
    xf->pos.z = xf->pos.z + delta->z;
}
