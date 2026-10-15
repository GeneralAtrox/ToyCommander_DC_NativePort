#include "game.h"

/* Fires weapon weapon_id of entity entity_id, aimed at target_id. Nothing happens unless the entity is a unit
 * that is not halted. A tracer weapon is spawned as a hit-scan; any other kind is launched as a projectile,
 * homing on the target at levels above 1. */
void Entity_FireWeapon(s32 entity_id, s32 weapon_id, s32 level, s32 point, s32 target_id)
{
    GameWorld *world;
    Entity *owner;
    Entity *target = NULL;
    WeaponDef *def;
    WeaponSlot slot = {0};

    if (entity_id == ENTITY_NONE) {
        return;
    }
    if (entity_id == ENTITY_SELF) {
        entity_id = g_currentEntityId;
    }

    world = g_world;
    owner = world->entities[entity_id - 1];
    if (owner->desc->kind < ENTITY_KIND_MIN_FLAGS) {
        return;
    }
    if (owner->state_flags & ENTITY_STATE_HALTED) {
        return;
    }

    if (level < WEAPON_LEVEL_MIN || level > WEAPON_LEVEL_MAX) {
        level = WEAPON_LEVEL_MIN;
    }
    if (weapon_id == 0) {
        return;
    }

    def = world->weapon_defs[weapon_id - 1];

    /* A one-shot slot holding just this weapon, at this level. */
    slot.level = level;
    slot.ammo = 1;
    slot.enabled = def;

    if (WeaponDef_GetKind(def) == WEAPON_KIND_TRACER) {
        Tracer_Spawn(owner, point, &slot);
        return;
    }

    if (target_id != ENTITY_NONE && level > WEAPON_LEVEL_MIN) {
        target = world->entities[target_id - 1];
    }
    Projectile_Spawn(owner, point, &slot, target, 1);
}
