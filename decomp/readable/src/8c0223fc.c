#include "game.h"

/* Fires the current entity's selected weapon. A tracer is hit-scan; any other kind launches a projectile, which
 * homes on the target only above level 1. Does nothing when there is no target, the current entity is halted,
 * or there is no weapon. An out-of-range level is treated as level 1 with no target. */
void Self_FireWeapon(const EntityRef *target, s32 weapon_id, s32 level, s32 point)
{
    GameWorld *world;
    Entity *owner;
    Entity *target_entity;
    WeaponDef *def;
    WeaponSlot slot;
    s32 kind;

    if (target == NULL) {
        return;
    }

    world = g_world;
    owner = world->entities[g_currentEntityId - 1];
    if ((owner->state_flags & ENTITY_STATE_HALTED) != 0) {
        return;
    }

    target_entity = target->entity;
    if (level < WEAPON_LEVEL_MIN || level > WEAPON_LEVEL_MAX) {
        target_entity = NULL;
        level = WEAPON_LEVEL_MIN;
    }
    if (weapon_id == 0) {
        return;
    }

    def = world->weapon_defs[weapon_id - 1];
    slot.level = level;
    slot.ammo = 1;
    slot.enabled = def;

    kind = WeaponDef_GetKind(def);
    if (kind == WEAPON_KIND_TRACER) {
        Tracer_Spawn(owner, point, &slot);
    } else {
        if (level > 1) {
            Projectile_Spawn(owner, point, &slot, target_entity, 1);
        } else {
            Projectile_Spawn(owner, point, &slot, NULL, 1);
        }
    }
}
