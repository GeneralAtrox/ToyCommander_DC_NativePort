#include "game.h"

/* Attaches viewport `view` to the transform `xf`: the camera eye sits cam_distance along the
 * transform's third rotation row from its position, and the camera extent follows the aspect. */
void Viewport_AttachCamera(s32 view, const Transform *xf)
{
    Viewport *vp = &g_viewports[view];
    ViewCamera *cam = &vp->camera;
    f32 cam_distance = vp->cam_distance;
    f32 extent_scale;

    vp->cam_state_a = 0;
    vp->cam_state_b = 0;
    vp->cam_state_c = 0;

    Xmtrx_LoadTransform(xf);
    Xmtrx_InvertRigid();
    Xmtrx_StoreMat3(&cam->rot);

    Vec3_Scale(&cam->eye, &cam->rot.row[2], cam_distance);
    Vec3_AddTo(&cam->eye, &xf->pos);

    extent_scale = cam_distance * 0.54999995f;
    cam->extent.x = vp->aspect_x * extent_scale;
    cam->extent.y = vp->aspect_y * extent_scale;
    cam->extent.z = 1.0f;

    Shape_FitBoxBound((BoxBody *)cam);
}
