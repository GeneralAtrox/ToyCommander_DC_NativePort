#include "game.h"

/* Draws the radar of a viewport: its icon at the top right of the HUD, and a blip for each other live unit with
 * a blip id that is closer to the unit than the icon's radius. */
void Hud_DrawRadar(Viewport *vp)
{
    Entity *self = VIEWPORT_ENTITY(vp);
    UnitDef *def = UNIT_DEF(self->ext.base);
    u8 *radar;
    s32 icon_id;
    RigidBody *body;
    Mat3 axes;
    Vec3 own_pos;
    HudRect *hud;
    f32 hud_x;
    f32 hud_y;
    SpriteTexture *tex;
    f32 radius;
    f32 radius_sq;
    GameWorld *world;
    Entity *node;

    if (def == 0) {
        return;
    }
    if ((def->flags & 0x1000u) == 0u) {
        return;
    }
    radar = *(u8 **)((u8 *)def + 0x7c);
    icon_id = *(s32 *)radar;
    if (icon_id <= 0) {
        return;
    }

    body = self->body;
    Mat3_Transpose((Mat3 *)&axes, (const Mat3 *)body);
    own_pos = body->xform.pos;
    hud = VIEWPORT_HUD(vp);
    hud_x = hud->right;
    hud_y = hud->top;

    tex = Texture_Get((u32)icon_id);
    if (tex != 0) {
        Hud_DrawIconRight(tex, hud_x, hud_y);
    }

    radius = *(f32 *)(radar + 0x4);
    radius_sq = radius * radius;

    world = g_world;
    node = *(Entity **)((u8 *)world + 0x228);
    while (node != 0) {
        EntityExtBase *ext = node->ext.base;
        s32 blip_id = *(s32 *)((u8 *)ext + 0x128);
        RigidBody *other;
        Vec3 offset;
        Vec3 blip_pos;
        f32 dist_sq;

        if (node != self && (node->state_flags & ENTITY_STATE_HALTED) == 0u && blip_id > 0) {
            other = node->body;
            offset.x = own_pos.x - other->xform.pos.x;
            offset.y = own_pos.y - other->xform.pos.y;
            offset.z = own_pos.z - other->xform.pos.z;
            Mat3_MulVec3((Vec3 *)&blip_pos, (const Mat3 *)&axes, (const Vec3 *)&offset);
            dist_sq = Vec3_LengthSq(&blip_pos);
            if (radius_sq > dist_sq) {
                Hud_DrawRadarBlip((const Vec3 *)&blip_pos, 0, blip_id, hud_x, hud_y, radius);
            }
        }
        node = *(Entity **)((u8 *)ext + 0x134);
    }
}
