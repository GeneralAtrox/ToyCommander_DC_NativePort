#include "game.h"

/* Range of the radar descriptor (UnitDef.ptr_7c): the word at +4. */
static f32 Radar_Range(const u8 *radar)
{
    return *(const f32 *)(radar + 4);
}

/* Draws the radar of the viewport's followed unit: its icon at the top right of the HUD area, then a blip for
 * each other unit within range, placed by its offset in the followed unit's own axes. */
void Hud_DrawRadar(Viewport *vp)
{
    Entity *followed = vp->followed;
    UnitDef *def = ENTITY_UNIT(followed)->def;
    const u8 *radar;
    s32 texture_id;
    RigidBody *body;
    Mat3 inv_rot;
    Vec3 pos;
    HudRect *hud;
    f32 hud_right;
    f32 hud_top;
    SpriteTexture *tex;
    f32 range;
    f32 range_sq;
    GameWorld *world;
    Entity *shadow;

    if (def == NULL) {
        return;
    }
    /* UnitDef.flags bit 0x1000 (no name in the headers) */
    if ((def->flags & 0x1000u) == 0u) {
        return;
    }

    /* Radar descriptor: word 0 is the texture id (<= 0: none), word 1 the range (no struct yet). */
    radar = (const u8 *)def->ptr_7c;
    texture_id = *(const s32 *)radar;
    if (texture_id <= 0) {
        return;
    }

    body = followed->body;
    Mat3_Transpose(&inv_rot, &body->xform.rot);
    pos = body->xform.pos;

    hud = VIEWPORT_HUD(vp);
    hud_right = hud->right;
    hud_top = hud->top;
    tex = Texture_Get((u32)texture_id);
    if (tex != NULL) {
        Hud_DrawIconRight(tex, hud_right, hud_top);
    }

    range = Radar_Range(radar);
    range_sq = range * range;

    world = g_world;
    shadow = world->shadow_list.head;
    while (shadow != NULL) {
        UnitExt *unit = ENTITY_UNIT(shadow);

        if (shadow != followed && (shadow->state_flags & ENTITY_STATE_HALTED) == 0u
            && unit->player_num > 0) {
            RigidBody *other = shadow->body;
            Vec3 offset;
            Vec3 local_offset;
            f32 dist_sq;

            offset.x = pos.x - other->xform.pos.x;
            offset.y = pos.y - other->xform.pos.y;
            offset.z = pos.z - other->xform.pos.z;
            Mat3_MulVec3(&local_offset, &inv_rot, &offset);
            dist_sq = Vec3_LengthSq(&local_offset);
            if (range_sq > dist_sq) {
                Hud_DrawRadarBlip(&local_offset, tex, unit->player_num, hud_right, hud_top,
                                  Radar_Range(radar));
            }
        }
        shadow = ENTITY_EXT_SHADOW_NEXT(unit);
    }
}
