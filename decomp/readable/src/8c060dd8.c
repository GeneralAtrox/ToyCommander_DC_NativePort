#include "game.h"

/* Writes the point in front of the camera on its view axis: the camera position plus the view forward scaled
 * by -g_nearZ. */
void Camera_GetNearPoint(Vec3 *out)
{
    Vec3 forward = g_viewTransform.rot.row[2];
    f32 scale = -g_nearZ;
    f32 offsetX = forward.x * scale;
    f32 offsetY = forward.y * scale;
    f32 offsetZ = forward.z * scale;
    f32 pointX;
    f32 pointY;
    f32 pointZ;

    out->z = offsetZ;
    out->y = offsetY;
    out->x = offsetX;

    pointX = g_cameraTransform.pos.x + out->x;
    pointY = g_cameraTransform.pos.y + out->y;
    pointZ = g_cameraTransform.pos.z + out->z;

    out->z = pointZ;
    out->y = pointY;
    out->x = pointX;
}
