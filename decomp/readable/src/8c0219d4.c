#include "game.h"

/* Puts a unit's health, fuel and slot 1..3 ammo back to the values its player's viewport saved (Unit_SaveStats),
 * then starts the fuel meter from the restored fuel. Only used in group-9 scenes. */
void Unit_RestoreStats(s32 id)
{
    GameWorld *world;
    Entity *entity;
    UnitExt *unit;
    Viewport *view;
    SavedUnitStats *savedStats;
    s32 slotIndex;

    if (g_sceneIsGroup9 == 0u) {
        return;
    }
    if (id == ENTITY_NONE) {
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
    view = &g_viewports[UNIT_PLAYER_INDEX(unit)];
    savedStats = VIEWPORT_SAVED_STATS(view);

    unit->health = sh4_ftrc(savedStats->health * (f32)unit->max_health);
    unit->fuel = sh4_ftrc(savedStats->fuel * (f32)unit->fuel_max);
    for (slotIndex = 1; slotIndex < WEAPON_SLOT_COUNT; slotIndex++) {
        unit->slots[slotIndex].ammo = savedStats->ammo[slotIndex - 1];
    }

    if (unit->health <= 0) {
        unit->health = 1;
    }

    MeterAnim_Start(&unit->fuel_meter, 0, unit->fuel, unit->fuel);
}
