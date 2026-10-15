#include "game.h"

/* Keeps a group-9 unit's health, fuel and slot 1..3 ammo in its player's viewport, so they can be restored
 * after the next scene. */
void Unit_SaveStats(s32 id)
{
    GameWorld *world;
    Entity *entity;
    UnitExt *unit;
    SavedUnitStats *saved;
    s32 i;

    if (g_sceneIsGroup9 == 0 || id == ENTITY_NONE) {
        return;
    }
    if (id == ENTITY_SELF) {
        id = g_currentEntityId;
    }

    world = g_world;
    entity = world->entities[id - 1];
    if (entity->desc->kind < ENTITY_KIND_UNIT) {
        return;
    }

    unit = ENTITY_UNIT(entity);
    saved = VIEWPORT_SAVED_STATS(&g_viewports[UNIT_PLAYER_INDEX(unit)]);
    saved->health = (f32)unit->health / (f32)unit->max_health;
    saved->fuel = (f32)unit->fuel / (f32)unit->fuel_max;
    for (i = 0; i < 3; i++) {
        saved->ammo[i] = unit->slots[i + 1].ammo;
    }
}
