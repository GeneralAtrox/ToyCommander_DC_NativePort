#include "game.h"

/* Loads the new transform into the transform matrix, then refreshes the camera's view. */
void Camera_SetTransform(const Transform *xf)
{
    Xmtrx_LoadTransform(xf);
    Camera_UpdateViewTransform();
}
