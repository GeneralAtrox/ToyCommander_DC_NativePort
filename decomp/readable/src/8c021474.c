#include "game.h"

/* Resets a unit (entity kinds 10 to 12) to its spawn state: health, fuel, weapon slots, throttle ramp and the
 * body's track values. Other kinds are left alone. */
void Unit_ResetById(s32 id)
{
    GameWorld *world;
    Entity *entity;
    UnitExt *unit;
    EntityExtB *listB;
    RigidBody *body;
    s32 entityId;
    s32 kind;
    s32 i;

    if (id == ENTITY_NONE) {
        return;
    }

    entityId = id;
    if (id == ENTITY_SELF) {
        entityId = g_currentEntityId;
    }

    world = g_world;
    entity = world->entities[entityId - 1];
    kind = entity->desc->kind;
    if (kind < ENTITY_KIND_UNIT_K10) {
        return;
    }

    unit = ENTITY_UNIT(entity);
    listB = entity->ext.b;

    listB->cam_mode = 1;
    listB->cam_index = 1;

    /* Accel is the spawn accel, scaled. The literal is the original's constant, one step below ACCEL_SCALE_UNIT. */
    ENTITY_EXT_ACCEL(listB).dir = ENTITY_EXT_ACCEL_DIR_INIT(listB);
    ENTITY_EXT_ACCEL(listB).scale = ENTITY_EXT_ACCEL_SCALE_INIT(listB) * 0.00019999997f;
    listB->gravity_zone = 0;

    entity->state_flags &= ~(ENTITY_STATE_BONUS_TIME | ENTITY_STATE_FUEL_EMPTY);

    Ramp_Init(&unit->throttle);

    unit->fuel = unit->fuel_max;
    MeterAnim_Start(&unit->fuel_meter, 0, unit->fuel, unit->fuel);

    unit->health = unit->max_health;
    unit->weapon = -1;

    for (i = 0; i < WEAPON_SLOT_COUNT; i++) {
        WeaponSlot *slot = &unit->slots[i];
        WeaponSlotInit *init = WEAPON_SLOT_INIT(slot);

        if (init->weapon != 0) {
            if (i != 0 && unit->weapon == -1) {
                unit->weapon = i;
            }
            slot->level = init->level;
            slot->ammo = init->ammo;
        }
    }

    RigidDynamics_ClearMotion(&entity->body->dyn);

    kind = entity->desc->kind;
    body = entity->body;
    if (kind == ENTITY_KIND_UNIT_K10) {
        BODY_TURN_RATE(body) = 0.0f;
        BODY_FWD_ACCEL(body) = 0.0f;
        *(f32 *)((u8 *)body + 0x13c) = 0.0f;
    } else if (kind == ENTITY_KIND_UNIT_K11) {
        *(f32 *)((u8 *)body + 0x144) = 0.0f;
        *(f32 *)((u8 *)body + 0x148) = 0.0f;
        BODY_TURN_RATE(body) = 0.0f;
        entity->state_flags |= ENTITY_STATE_HOLD_TILT;
        Body_UseK11Step(body);
    } else if (kind == ENTITY_KIND_UNIT_K12) {
        *(f32 *)((u8 *)body + 0x134) = 0.0f;
        *(f32 *)((u8 *)body + 0x13c) = 0.0f;
        BODY_FWD_ACCEL(body) = 0.0f;
    }

    if (unit->player) {
        VIEWPORT_LOCK(unit->player) = 0u;
    }
}
