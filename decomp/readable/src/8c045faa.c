#include "game.h"

/* Sets the velocity to the launch speed along the projectile's heading, plus the owner's speed when the owner is
 * damageable. */
static void Projectile_SetLaunchVelocity(Projectile *p)
{
    const WeaponLaunch *launch;
    Vec3 dir;
    f32 owner_speed;

    launch = WeaponDef_GetLaunch(p->def, p->level);
    if (launch == NULL) {
        return;
    }
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = launch->speed;
    if ((p->owner->state_flags & ENTITY_STATE_DAMAGEABLE) != 0) {
        owner_speed = sh4_fsqrt_rm(Vec3_LengthSq(&p->owner->body->dyn.velocity));
        dir.z = dir.z + owner_speed;
    }
    Mat3_MulVec3(&p->dyn.velocity, &p->xform.rot, &dir);
}

/* Moves the projectile to a teleport zone's transform, relaunches it and plays the teleport sound and effect.
 * Returns 1 when the projectile was inside the zone. */
static s32 Projectile_TeleportThroughZone(Projectile *p, Zone *zone)
{
    if (Zone_ContainsPoint(&p->xform.pos, zone) == 0) {
        return 0;
    }
    Mem_Copy(&p->xform.pos, &zone->data.teleport, (u32)sizeof(Transform));
    p->prev_pos = p->xform.pos;
    if ((p->flags & PROJECTILE_DYNAMICS) != 0) {
        Projectile_SetLaunchVelocity(p);
    }
    GridNode_Update(&p->grid);
    if (g_worldSoundsMuted == 0) {
        Sound_Play(World_GetSoundDef(SOUND_TELEPORT), &p->xform.pos, NULL, NULL, 0.0f, 1);
    }
    Effect_Spawn(World_GetEffectDef(EFFECT_TELEPORT), 0, &p->xform, NULL, 0, 0, NULL);
    Projectile_ClearBeam(p);
    return 1;
}

/* Plays the weapon's zone effect and sound when the projectile enters a material zone it is not already in.
 * Returns 1 while the projectile is inside the zone. */
static s32 Projectile_EnterMaterialZone(Projectile *p, Zone *zone)
{
    const WeaponZoneLevel *zone_fx;
    const EffectDef *effect;
    Transform origin;

    if (Zone_ContainsPoint(&p->xform.pos, zone) == 0) {
        return 0;
    }
    if (p->zone_id != zone->id) {
        zone_fx = WeaponDef_GetZoneFx(p->def, zone->data.material, p->level);
        if (zone_fx != NULL) {
            if (zone_fx->effect != 0) {
                origin.pos = p->xform.pos;
                Mat3_SetScale(&origin.rot, 1.0f);
                effect = World_GetEffectDef(zone_fx->effect);
                Effect_Spawn(effect, 0, &origin, NULL, 0, 0, NULL);
            }
            if (zone_fx->sound != 0 && g_worldSoundsMuted == 0) {
                Sound_Play(World_GetSoundDef(zone_fx->sound), &p->xform.pos, NULL, NULL, 0.0f, 1);
            }
        }
        p->zone_id = zone->id;
    }
    return 1;
}

/* Handles the zone links of one grid cell. A zone object is handled once per grid query (its stamp). Returns 1
 * when the projectile is inside a material zone of the cell. */
static s32 Projectile_VisitZoneLinks(Projectile *p, SpatialGrid *grid, GridLink *link, s32 *teleported)
{
    s32 in_material = 0;
    GridObject *object;
    Zone *zone;

    while (link != NULL) {
        if (link->type == GRID_LINK_ZONE) {
            object = (GridObject *)link->entity;
            if (object->unknown_00 != grid->stamp) {
                object->unknown_00 = grid->stamp;
                zone = object->zone;
                if (zone->kind == ZONE_KIND_MATERIAL) {
                    if (Projectile_EnterMaterialZone(p, zone) != 0) {
                        in_material = 1;
                    }
                } else if (zone->kind == ZONE_KIND_TELEPORT && *teleported == 0) {
                    *teleported = Projectile_TeleportThroughZone(p, zone);
                }
            }
        }
        link = link->next;
    }
    return in_material;
}

/* Applies the material and teleport zones linked to the grid cells in the projectile's grid range. A projectile
 * outside every material zone loses its zone id. */
s32 Projectile_UpdateZones(Projectile *p)
{
    GameWorld *world;
    SpatialGrid *grid;
    GridRange *range;
    u32 slice_size;
    u32 row_base;
    u32 z_offset;
    u32 row_offset;
    s32 x;
    s32 y;
    s32 z;
    s32 in_material = 0;
    s32 teleported = 0;

    world = g_world;
    grid = world->mem.grid;
    range = GRID_NODE_RANGE(&p->grid);
    grid->stamp += 1;
    slice_size = (u32)grid->dim_x * (u32)grid->dim_y;
    z_offset = slice_size * (u32)range->min_z;
    row_base = (u32)grid->dim_x * (u32)range->min_y;

    for (z = range->min_z; z < range->max_z; z++) {
        row_offset = row_base;
        for (y = range->min_y; y < range->max_y; y++) {
            for (x = range->min_x; x < range->max_x; x++) {
                GridCell *cell = &grid->cells[(u32)x + z_offset + row_offset];

                if (Projectile_VisitZoneLinks(p, grid, cell->occluders, &teleported) != 0) {
                    in_material = 1;
                }
            }
            row_offset += (u32)grid->dim_x;
        }
        z_offset += slice_size;
    }

    if (in_material == 0) {
        p->zone_id = -1;
    }
    return 0;
}
