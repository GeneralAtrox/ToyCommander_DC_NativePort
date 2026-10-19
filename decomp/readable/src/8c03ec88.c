#include "game.h"

/* Sets up the projection and clip rectangle of a view, then copies its camera transform: the transform of the
 * entity whose body it follows, or the camera mount of the followed entity, which also picks the camera update. */
void Viewport_UpdateCamera(s32 view)
{
    Viewport *vp = &g_viewports[view];
    Entity *xf_entity;
    Entity *followed;
    Transform mount_xf = {0};
    s32 mount_index;

    Projection_Apply(VIEWPORT_PROJ(vp));

    if (g_sceneIsGroup9 != 0u && g_viewCount > 1) {
        sh4_set_r(14, sh4_r(14));
        Pvr_SetClipRect(vp->screen_x,
                        vp->screen_y,
                        vp->screen_x + vp->screen_w,
                        vp->screen_y + vp->screen_h);
    }

    xf_entity = (Entity *)(uintptr_t)vp->hud_off;
    if (xf_entity != NULL) {
        vp->prev_cam_xf = vp->cam_xf;
        vp->cam_xf = xf_entity->body->xform;
        Camera_SetTransform(&vp->cam_xf);
        return;
    }

    followed = vp->followed;
    if (followed == NULL) {
        return;
    }

    vp->prev_cam_xf = vp->cam_xf;

    mount_index = vp->mount_override;
    if (mount_index <= 0) {
        mount_index = followed->ext.b->cam_index;
    }
    /* The result is ignored: without a mount, mount_xf stays zero and is used as it is. */
    Entity_GetCamMount(followed, &mount_xf, followed->ext.b->cam_mode, mount_index);

    {
        Transform camera_xf = mount_xf;

        if (followed->desc->kind == CAM_ENTITY_KIND_A) {
            Camera_UpdateKind10(view,
                                camera_xf.rot.row[0].x, camera_xf.rot.row[0].y, camera_xf.rot.row[0].z,
                                camera_xf.rot.row[1].x, camera_xf.rot.row[1].y, camera_xf.rot.row[1].z,
                                camera_xf.rot.row[2].x, camera_xf.rot.row[2].y, camera_xf.rot.row[2].z,
                                camera_xf.pos.x, camera_xf.pos.y, camera_xf.pos.z);
        } else if (followed->desc->kind == CAM_ENTITY_KIND_B) {
            Camera_UpdateKind11(view,
                                camera_xf.rot.row[0].x, camera_xf.rot.row[0].y, camera_xf.rot.row[0].z,
                                camera_xf.rot.row[1].x, camera_xf.rot.row[1].y, camera_xf.rot.row[1].z,
                                camera_xf.rot.row[2].x, camera_xf.rot.row[2].y, camera_xf.rot.row[2].z,
                                camera_xf.pos.x, camera_xf.pos.y, camera_xf.pos.z);
        } else {
            Camera_UpdateDefault(view,
                                 camera_xf.rot.row[0].x, camera_xf.rot.row[0].y, camera_xf.rot.row[0].z,
                                 camera_xf.rot.row[1].x, camera_xf.rot.row[1].y, camera_xf.rot.row[1].z,
                                 camera_xf.rot.row[2].x, camera_xf.rot.row[2].y, camera_xf.rot.row[2].z,
                                 camera_xf.pos.x, camera_xf.pos.y, camera_xf.pos.z);
        }
    }
}
