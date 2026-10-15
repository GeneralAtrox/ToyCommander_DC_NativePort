#include "game.h"

/* Gives a pickup of kind `type` to unit and plays its sound. Returns 1 if the unit took it. */
s32 Pickup_Apply(s32 type, s32 amount, Entity *unit)
{
    RigidBody *body;
    s32 unarmed;
    s32 taken;
    u32 sound;

    if ((unit->state_flags & ENTITY_STATE_HALTED) != 0) {
        return 0;
    }

    unarmed = Unit_IsUnarmed(unit);
    if (unarmed != 0 && type >= PICKUP_MAIN_LEVEL && type <= PICKUP_AMMO3) {
        return 0;
    }

    body = unit->body;
    switch (type) {
    case PICKUP_MAIN_LEVEL:
        taken = Unit_RaiseMainWeaponLevel(unit);
        sound = SOUND_PICKUP_MAIN_LEVEL;
        break;
    case PICKUP_LEVELS:
        taken = Unit_RaiseWeaponLevels(unit);
        sound = SOUND_PICKUP_LEVELS;
        break;
    case PICKUP_AMMO1:
        taken = Unit_AddAmmo1(unit, amount);
        sound = SOUND_PICKUP_AMMO;
        break;
    case PICKUP_AMMO2:
        taken = Unit_AddAmmo2(unit, amount);
        sound = SOUND_PICKUP_AMMO;
        break;
    case PICKUP_AMMO3:
        taken = Unit_AddAmmo3(unit, amount);
        sound = SOUND_PICKUP_AMMO;
        break;
    case PICKUP_BONUS_TIME:
        taken = Unit_AddBonusTime(unit, amount);
        sound = SOUND_PICKUP_BONUS_TIME;
        break;
    case PICKUP_FUEL:
        taken = Unit_RefillFuel(unit);
        sound = SOUND_PICKUP_REFILL;
        break;
    case PICKUP_HEALTH:
        taken = Unit_RefillHealth(unit);
        sound = SOUND_PICKUP_REFILL;
        break;
    default:
        return 0;
    }

    if (taken == 0) {
        return 0;
    }
    Entity_PlaySoundAt((Entity *)&body->xform.pos, (u32)(uintptr_t)unit, (const Vec3 *)(uintptr_t)sound);
    return 1;
}
