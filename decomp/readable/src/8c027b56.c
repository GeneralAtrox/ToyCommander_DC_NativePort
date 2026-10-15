#include "game.h"

/* Makes ent the camera entity. Its projection uses the screen size, the shared world's clip planes, the pixel
 * aspect and the entity's grid_on word as the field of view. A NULL ent only clears the camera entity. */
void Camera_SetEntity(Entity *ent)
{
    s32 fov;
    s32 screen_height;
    s32 screen_width;
    f32 near_z;
    f32 far_z;

    if (ent != NULL) {
        fov = ent->ext.base->grid_on;
        screen_height = sh4_ftrc(g_screenHeight);
        near_z = g_sharedWorld.near_z;
        far_z = g_sharedWorld.far_z;
        screen_width = sh4_ftrc(g_screenWidth);
        Projection_SetPerspective(g_pixelAspect, near_z, far_z, &g_entityCamProj, 0, 0, screen_width, screen_height, fov);
    }
    g_cameraEntity = ent;
}
