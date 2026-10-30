#include "game.h"

/* Rebuilds g_viewTransform from g_cameraTransform: the camera transform goes
   through Xmtrx_StoreTransform, is inverted rigidly, and the result comes back out
   through Xmtrx_StoreTransform into the view transform. */
void Camera_UpdateViewTransform(void)
{
    /* The caller reads r5 back after this function returns, so keep the entry value. */
    u32 extraArg = sh4_r(5);

    Xmtrx_StoreTransform(&g_cameraTransform);
    Xmtrx_InvertRigid();
    Xmtrx_StoreTransform(&g_viewTransform);
    Camera_UpdateFrustum();

    /* r4 leaves the frustum update pointing 0x58 bytes before g_viewTransform. */
    sh4_set_r(4, (u32)(uintptr_t)((u8 *)&g_viewTransform - 0x58));
    sh4_set_r(5, extraArg);
}
