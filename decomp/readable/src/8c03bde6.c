#include "game.h"

/* A pointer field of a UnitDef holds an offset from the def; add the def's address to turn it into a pointer. */
static void relocate_field(void *field, const UnitDef *def)
{
    u32 *word = (u32 *)field;

    *word += (u32)(uintptr_t)def;
}

/* Turns the offsets in every UnitDef of the world into pointers. */
void Scene_RelocUnitDefs(void)
{
    s32 id;

    for (id = 1; ; id++) {
        GameWorld *world = g_world;
        s32 count = world->unit_def_count;
        UnitDef *def;

        if (id > count) {
            break;
        }
        def = UnitDefs_Get(world->unit_defs, count, id);

        relocate_field(&def->steer, def);
        relocate_field(&def->wheels, def);
        relocate_field(&def->spin_x, def);
        relocate_field(&def->spin_y, def);
        relocate_field(&def->spin_z, def);
        relocate_field(&def->guns, def);
        relocate_field(&def->launchers, def);
        relocate_field(&def->gun_pitch, def);
        relocate_field(&def->beams, def);
        relocate_field(&def->slot_icons, def);
        relocate_field(&def->static_pose, def);
        relocate_field(&def->motor_sound, def);
        relocate_field(&def->action_sound, def);
        relocate_field(&def->turn_sound, def);
        relocate_field(&def->body_points, def);
        relocate_field(&def->value_64, def);
        relocate_field(&def->ptr_6c, def);
        relocate_field(&def->ptr_70, def);
        relocate_field(&def->ptr_74, def);
        relocate_field(&def->ptr_78, def);
        relocate_field(&def->ptr_7c, def);
        relocate_field(&def->meters, def);
        relocate_field(&def->meters_alt, def);
        relocate_field(&def->unknown_88, def);
        relocate_field(&def->engine, def);
        relocate_field(&def->unknown_90, def);
        relocate_field(&def->tread_rates, def);
    }
}
