#include "game.h"

/* Draws the HUD of one player's view: the weapon slots of its unit (an unarmed unit shows its item slots
 * instead), the radar and the scene's overlays, then the meters and the time or score. A view without a
 * unit, or whose unit has no kind data or definition, draws nothing. The argument is the player index into
 * g_viewports (the raw code computes the view from it), so its value is taken as the index. */
void Hud_DrawViewport(Viewport *vp)
{
    s32 player = (s32)(uintptr_t)vp;
    Viewport *view = &g_viewports[player];
    Entity *unit;
    UnitExt *ext;
    GameWorld *world;
    HudRect *hud;
    f32 slot_x;
    f32 slot_y;
    s32 weapon;
    s32 show_ammo;

    unit = view->followed;
    if (unit == NULL) {
        return;
    }
    ext = unit->ext.unit;
    if (ext == NULL || ext->def == NULL) {
        return;
    }

    if (Unit_IsUnarmed(unit)) {
        if (g_sceneIsGroup9 == 0) {
            Hud_DrawUnitSlots(view, unit);
        }
    } else {
        hud = VIEWPORT_HUD(view);
        slot_x = hud->left;
        slot_y = hud->bottom;
        if (ext->slots[0].enabled != NULL) {
            slot_x = Hud_DrawWeaponSlot(&ext->slots[0], 0, slot_x, slot_y);
        }
        weapon = ext->weapon;
        if (weapon != -1 && ext->slots[weapon].enabled != NULL) {
            /* slot 1 of a unit with ENTITY_STATE_SLOT1_LOCKED takes no ammo, so its ammo is not shown */
            show_ammo = !((unit->state_flags & ENTITY_STATE_SLOT1_LOCKED) != 0 && weapon == 1);
            (void)Hud_DrawWeaponSlot(&ext->slots[weapon], show_ammo, slot_x, slot_y);
        }
    }

    if (g_sceneIsGroup9 != 0) {
        Hud_DrawPlayerMarkers(view);
        Hud_DrawTeamIcon(view);
    } else {
        world = g_world;
        if (world->target != 0 && world->target_pos != NULL) {
            Hud_DrawDirectionArrow(view);
        }
        Hud_DrawRadar(view);
        if (g_gameMode != GAME_MODE_PLAYER_VIEWS) {
            Hud_DrawUnitIcons(view);
        }
    }

    Hud_DrawViewportMeters(view);
    Hud_DrawTimeOrScore(player);
}
