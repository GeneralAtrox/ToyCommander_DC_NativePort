#include "game.h"

/* Updates one viewport's camera: its clip rectangle, then its camera transform and the camera update for the
 * kind of the entity it follows. */
void Viewport_UpdateCamera(s32 view)
{
    Viewport *vp = &g_viewports[view];
    Entity *attached;
    Entity *cam_ent;
    EntityExtB *cam_ext;
    s32 mount_index;
    s32 kind;

    Projection_Apply(VIEWPORT_PROJ(vp));

    if (g_sceneIsGroup9 != 0 && g_viewCount > 1) {
        Pvr_SetClipRect(vp->screen_x, vp->screen_y,
                        vp->screen_x + vp->screen_w, vp->screen_y + vp->screen_h);
    }

    /* Word 0x94 of the viewport holds the entity whose body the camera is attached to. */
    attached = (Entity *)(uintptr_t)*(u32 *)((u8 *)vp + 0x94);
    if (attached != NULL) {
        vp->prev_cam_xf = vp->cam_xf;
        vp->cam_xf = attached->body->xform;
        Camera_SetTransform(&vp->cam_xf);
        return;
    }

    cam_ent = vp->followed;
    if (cam_ent == NULL) {
        return;
    }

    cam_ext = cam_ent->ext.b;
    vp->prev_cam_xf = vp->cam_xf;

    mount_index = vp->mount_override;
    if (mount_index <= 0) {
        mount_index = cam_ext->cam_index;
    }
    Entity_GetCamMount(cam_ent, NULL, cam_ext->cam_mode, mount_index);

    /* The camera transform the callee uses as scratch is unset, so all twelve of its words are zero. */
    kind = cam_ent->desc->kind;
    if (kind == CAM_ENTITY_KIND_A) {
        Camera_UpdateKind10(view, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    } else if (kind == CAM_ENTITY_KIND_B) {
        Camera_UpdateKind11(view, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    } else {
        Camera_UpdateDefault(view, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    }
}
