#include "game.h"

/* Draws the unit slot row of the HUD: one frame per slot, from the HUD's left edge, 70 units apart, 72 units
 * above its bottom edge. The selected slot gets the selected frame, and a unit held in a slot shows its HUD
 * icon over the frame. The icon's layer offset is slightly smaller, so it draws on top of the frame. */
void Hud_DrawUnitSlots(Viewport *vp, Entity *unit)
{
    EntityExtBase *ext = unit->ext.base;
    UnitDef *def = UNIT_DEF(ext);
    UnitSlots *slots = UNIT_SLOTS(ext);
    HudSlotIcons *icons = def->slot_icons;
    HudRect *hud = VIEWPORT_HUD(vp);
    Entity **item = slots->items;
    f32 x = hud->left;
    f32 y = hud->bottom - 72.0f;
    s32 i = 0;

    while (i < icons->count) {
        SpriteTexture *frame;
        Entity *held;
        s32 held_icon;

        if (i == slots->selected) {
            frame = Texture_Get(icons->frame_selected_tex);
        } else {
            frame = Texture_Get(icons->frame_tex);
        }
        Hud_DrawIconAtLayer(frame, x, y, 0.1002f);

        held = *item;
        if (held != NULL) {
            held_icon = UNIT_HUD_ICON(held->ext.base);
            if (held_icon > 0) {
                Hud_DrawIconAtLayer(Texture_Get((u32)held_icon), x, y, 0.100099996f);
            }
        }

        x = x + 70.0f;
        i++;
        item++;
    }
}
