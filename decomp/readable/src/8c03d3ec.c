#include "game.h"

/* Moves the viewport's camera to the mount of the entity it follows. The previous camera transform is kept
 * in prev_cam_xf. */
void Viewport_SnapCameraToMount(Viewport *vp)
{
    Entity *followed = vp->followed;
    EntityExtB *ext = followed->ext.b;

    Entity_GetCamMount(followed, &vp->cam_xf, ext->cam_mode, ext->cam_index);
    vp->prev_cam_xf = vp->cam_xf;
}
