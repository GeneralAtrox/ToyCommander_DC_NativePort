#include "game.h"

/* Applies the viewport's projection and, for several views on a group 9 scene, its screen clip. Then it places the
 * camera: from the entity stored in the viewport (word 0x94), or from the followed entity's camera mount. */
void Viewport_UpdateCamera(s32 view)
{
    Viewport *viewport = &g_viewports[view];
    Transform mount_xf;
    Transform camera_xf;
    Entity *body_entity;
    Entity *followed;
    EntityExtB *ext;
    s32 mount_index;
    s32 follow_kind;

    Projection_Apply(VIEWPORT_PROJ(viewport));
    if (g_sceneIsGroup9 != 0u && g_viewCount > 1) {
        sh4_set_r(14, sh4_r(14));
        Pvr_SetClipRect(viewport->screen_x, viewport->screen_y,
                        viewport->screen_x + viewport->screen_w,
                        viewport->screen_y + viewport->screen_h);
    }

    /* The viewport's word 0x94 (declared hud_off) holds an entity pointer here. */
    body_entity = (Entity *)(uintptr_t)viewport->hud_off;
    if (body_entity != NULL) {
        viewport->prev_cam_xf = viewport->cam_xf;
        viewport->cam_xf = body_entity->body->xform;
        Camera_SetTransform(&viewport->cam_xf);
        return;
    }

    followed = viewport->followed;
    if (followed == NULL) {
        return;
    }
    ext = followed->ext.b;
    viewport->prev_cam_xf = viewport->cam_xf;
    mount_index = viewport->mount_override;
    if (mount_index <= 0) {
        mount_index = ext->cam_index;
    }
    Entity_GetCamMount(followed, &mount_xf, ext->cam_mode, mount_index);
    follow_kind = followed->desc->kind;
    camera_xf = mount_xf;

    if (follow_kind == CAM_ENTITY_KIND_A) {
        Camera_UpdateKind10(view,
                            camera_xf.rot.row[0].x, camera_xf.rot.row[0].y, camera_xf.rot.row[0].z,
                            camera_xf.rot.row[1].x, camera_xf.rot.row[1].y, camera_xf.rot.row[1].z,
                            camera_xf.rot.row[2].x, camera_xf.rot.row[2].y, camera_xf.rot.row[2].z,
                            camera_xf.pos.x, camera_xf.pos.y, camera_xf.pos.z);
    } else if (follow_kind == CAM_ENTITY_KIND_B) {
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
