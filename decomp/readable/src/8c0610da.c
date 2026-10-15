#include "game.h"

/* Rebuilds g_viewTransform from g_cameraTransform: the camera transform goes
   through Xmtrx_StoreTransform, is inverted rigidly, and the result comes back out
   through Xmtrx_StoreTransform into the view transform. */
void Camera_UpdateViewTransform(void)
{
    Xmtrx_StoreTransform(&g_cameraTransform);
    Xmtrx_InvertRigid();
    Xmtrx_StoreTransform(&g_viewTransform);
    Camera_UpdateFrustum();
}
