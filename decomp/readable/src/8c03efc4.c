#include "game.h"

/* Draws one weapon slot's icon at (x, y), with its ammo count to the left of it when show_ammo is set.
 * Returns the x where the next slot starts. An empty slot, or one with no icon, draws nothing. */
f32 Hud_DrawWeaponSlot(WeaponSlot *slot, s32 show_ammo, f32 x, f32 y)
{
    WeaponDef *def;
    u32 icon_id;
    SpriteTexture *tex;
    f32 ammo_offset;

    if (slot->enabled == 0) {
        return x;
    }

    def = WEAPON_SLOT_DEF(slot);
    if (g_sceneIsGroup9 == 0) {
        icon_id = WeaponDef_GetIcon(def, slot->level);
    } else {
        icon_id = WeaponDef_GetIconAlt(def, slot->level);
    }
    if ((s32)icon_id <= 0) {
        return x;
    }

    y = y - 19.0f;

    if (show_ammo != 0) {
        if (g_sceneIsGroup9 == 0) {
            ammo_offset = 16.0f;
        } else {
            ammo_offset = 4.0f;
        }
        Hud_DrawAmmoCount(slot->ammo, x + ammo_offset, y);
    }

    /* Scene group 9 uses different offsets. */
    if (g_sceneIsGroup9 == 0) {
        y = y - 63.0f;
    } else {
        y = y - 33.0f;
    }

    tex = Texture_Get(icon_id);
    Hud_DrawIcon(tex, x, y);

    if (g_sceneIsGroup9 == 0) {
        x = x + 70.0f;
    } else {
        x = x + 35.0f;
    }
    return x;
}
