#include "game.h"

/* Takes a free projectile from the pool: the free hint if there is one, else the first item not in use. */
static Projectile *Projectile_TakeSlot(WorldPool *pool)
{
    Projectile *item;
    s32 index;

    if (pool->free_hint != NULL) {
        item = (Projectile *)pool->free_hint;
        pool->free_hint = NULL;
        return item;
    }
    item = (Projectile *)pool->items;
    for (index = 0; index < pool->capacity && item->flags != 0u; index++) {
        item++;
    }
    return item;
}

/* A homing projectile locks onto the owner's player when the owner is a player's unit. */
static void Projectile_SetLockPlayer(Projectile *proj, Entity *owner)
{
    Player *player;

    if ((owner->state_flags & ENTITY_STATE_PLAYER) == 0u) {
        proj->lock_player = NULL;
        return;
    }
    player = owner->ext.unit->player;
    if (player != NULL) {
        proj->lock_player = player;
        return;
    }
    proj->flags &= ~PROJECTILE_HOMING;
    proj->target = NULL;
    proj->lock_player = NULL;
}

/* Spawns a projectile of the weapon in slot, launched from body point of owner, into the world's projectile
 * pool. The weapon kind sets how it flies. Always returns 0. */
s32 Projectile_Spawn(Entity *owner, s32 point, const WeaponSlot *slot, Entity *target, s32 play_sound)
{
    GameWorld *world = g_world;
    WorldPool *pool = PROJECTILE_POOL(world);
    Projectile *proj;
    Transform *cached;
    s32 kind;

    if (pool->used == pool->capacity) {
        return 0;
    }

    proj = Projectile_TakeSlot(pool);
    proj->next = (Projectile *)pool->active;
    pool->active = proj;
    proj->flags = PROJECTILE_SPAWN_FLAGS;
    proj->seq = g_projectileSeq;
    g_projectileSeq += 1u;
    proj->owner = owner;
    proj->node_anims = NULL;
    proj->point = point;
    proj->def = slot->enabled;
    proj->level = slot->level;
    proj->unknown_0f4 = 0u;
    proj->zone_id = -1;

    proj->grid.type = GRID_LINK_PROJECTILE;
    proj->grid.owner = proj;
    proj->grid.xf = &proj->xform;
    proj->grid.insert = GRID_INSERT_OBJECT;
    proj->grid.remove = GRID_REMOVE_OBJECT;

    /* The cached copy of the transform starts at the origin with unit scale. */
    cached = (Transform *)(void *)proj->grid.cached_xf;
    cached->pos.x = 0.0f;
    cached->pos.y = 0.0f;
    cached->pos.z = 0.0f;
    Mat3_SetScale(&cached->rot, 1.0f);

    proj->loop_sound = 0;
    proj->dyn.pre_step = NULL;
    proj->dyn.post_step = NULL;
    proj->gravity = g_defaultGravity;
    pool->used += 1;

    kind = WeaponDef_GetKind(proj->def);
    if (kind == WEAPON_KIND_MISSILE) {
        proj->flags |= PROJECTILE_MISSILE | PROJECTILE_DYNAMICS;
        if (target != NULL) {
            proj->flags |= PROJECTILE_HOMING;
            proj->target = target;
        }
        Projectile_SetLockPlayer(proj, owner);
    } else if (kind == WEAPON_KIND_BALLISTIC) {
        const WeaponLaunch *launch;

        proj->flags |= PROJECTILE_ORIENT;
        launch = WeaponDef_GetLaunch(proj->def, proj->level);
        if (launch != NULL) {
            proj->flags |= PROJECTILE_DYNAMICS;
            proj->dyn.unknown_88 = (u32)(uintptr_t)proj;
            proj->dyn.pre_step = PROJECTILE_BALLISTIC_STEP;
        }
    } else if (kind == WEAPON_KIND_MINE) {
        if (owner->desc->kind >= ENTITY_KIND_FIRST_BODY) {
            proj->gravity = owner->ext.base->accel_dir;
        }
        /* Past half the pool, the oldest mine is freed first. */
        if ((s32)PROJECTILE_MINE_COUNT(world) >= pool->capacity / 2) {
            Projectiles_FreeOldestMine();
        }
        proj->flags |= PROJECTILE_MINE;
        PROJECTILE_MINE_COUNT(world) += 1u;
    }

    if (proj->dyn.pre_step != NULL && owner->desc->kind >= ENTITY_KIND_FIRST_BODY) {
        EntityExtBase *ext = owner->ext.base;

        proj->gravity.x = ext->accel_dir.x * ext->accel_scale;
        proj->gravity.y = ext->accel_dir.y * ext->accel_scale;
        proj->gravity.z = ext->accel_dir.z * ext->accel_scale;
    }

    if (play_sound != 0) {
        proj->flags |= PROJECTILE_LAUNCH_SOUND;
    }
    return 0;
}
