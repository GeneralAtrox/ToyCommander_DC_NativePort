#include "game.h"

/* A pointer word of a loaded WeaponDef holds an offset from the definition; the address is the offset plus the
 * definition's own address. */
static void *rebase_ptr(const void *base, const void *offset)
{
    return (void *)((uintptr_t)offset + (uintptr_t)base);
}

/* Turns the pointer fields of every weapon definition in the current world from offsets into addresses. */
void Scene_RelocWeaponDefs(void)
{
    GameWorld *world = g_world;
    WeaponDef *weapon;
    s32 index;

    for (index = 1; index <= world->weapon_def_count; index++) {
        weapon = world->weapon_defs[index - 1];

        weapon->aim_icons = rebase_ptr(weapon, weapon->aim_icons);
        weapon->mesh = rebase_ptr(weapon, weapon->mesh);
        weapon->impact_fx = rebase_ptr(weapon, weapon->impact_fx);
        weapon->expire_fx = rebase_ptr(weapon, weapon->expire_fx);
        weapon->trail = rebase_ptr(weapon, weapon->trail);
        weapon->launch_fx = rebase_ptr(weapon, weapon->launch_fx);
        weapon->fire_rate[0] = rebase_ptr(weapon, weapon->fire_rate[0]);
        weapon->fire_rate[1] = rebase_ptr(weapon, weapon->fire_rate[1]);
        weapon->fire_rate[2] = rebase_ptr(weapon, weapon->fire_rate[2]);
        weapon->damage = rebase_ptr(weapon, weapon->damage);
        weapon->icons = rebase_ptr(weapon, weapon->icons);
        weapon->icons_alt = rebase_ptr(weapon, weapon->icons_alt);
        weapon->lifetime = rebase_ptr(weapon, weapon->lifetime);
        weapon->range = rebase_ptr(weapon, weapon->range);
        weapon->impact_sound = rebase_ptr(weapon, weapon->impact_sound);
        weapon->hit_sound = rebase_ptr(weapon, weapon->hit_sound);
        weapon->expire_sound = rebase_ptr(weapon, weapon->expire_sound);
        weapon->loop_sound = rebase_ptr(weapon, weapon->loop_sound);
        weapon->launch_sound = rebase_ptr(weapon, weapon->launch_sound);
        weapon->kind = rebase_ptr(weapon, weapon->kind);
        weapon->launch = rebase_ptr(weapon, weapon->launch);
        weapon->zone_fx = rebase_ptr(weapon, weapon->zone_fx);
        weapon->beam = rebase_ptr(weapon, weapon->beam);
    }
}
