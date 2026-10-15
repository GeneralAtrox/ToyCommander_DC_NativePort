#include "game.h"

/* Draws a projectile unless it is still pending. Its lights and grid range are added unless it has the lifetime
 * flag, then its mesh is drawn. A mine is moved along its gravity vector while it is drawn, then put back. */
void Projectile_Draw(Projectile *proj)
{
    Vec3 saved_pos = { 0.0f, 0.0f, 0.0f };
    u32 in_frustum;
    s32 box_visible;
    s32 angle;
    f32 scale;

    if ((proj->flags & PROJECTILE_PENDING) != 0) {
        return;
    }

    MeshNode_GetBoundCorners((const MeshNode *)proj, (Vec3 *)proj->unknown_154);

    in_frustum = MeshNode_CullToFrustum((MeshNode *)proj);
    if (in_frustum == 0) {
        return;
    }

    box_visible = Occluders_BoxVisible((const Vec3 *)proj->unknown_154);
    if (box_visible == 0) {
        return;
    }

    Light_SetList(NULL);

    if ((proj->flags & PROJECTILE_LIFETIME) == 0) {
        Lights_AddWorldLights();
        Lights_AddInGridRange(&proj->grid);
    }

    if ((proj->flags & PROJECTILE_MINE) != 0) {
        saved_pos = proj->xform.pos;
        angle = (s32)((proj->seq << 12) + g_gameTime * 0x28);
        scale = Math_Cos(angle) * 5.0f;
        proj->xform.pos.x = proj->xform.pos.x + proj->gravity.x * scale;
        proj->xform.pos.y = proj->xform.pos.y + proj->gravity.y * scale;
        proj->xform.pos.z = proj->xform.pos.z + proj->gravity.z * scale;
    }

    MeshNode_Draw((MeshNode *)proj, 2);

    if ((proj->flags & PROJECTILE_MINE) != 0) {
        proj->xform.pos = saved_pos;
    }
}
