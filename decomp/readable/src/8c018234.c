#include "game.h"

/* Spawns an effect by id at a transform, with no user data and no position callback. */
static void Tracer_SpawnEffect(s32 effect_id, const Transform *origin)
{
    const EffectDef *def = World_GetEffectDef(effect_id);

    Effect_Spawn(def, 0u, origin, NULL, 0u, 0u, NULL);
}

/* Plays a sound id at a position. */
static void Tracer_PlaySound(s32 sound_id, const Vec3 *pos)
{
    const SoundDef *def = World_GetSoundDef(sound_id);

    Sound_Play(def, pos, NULL, NULL, 0.0f, 1);
}

/* The shooter is recorded on the hit entity. A damageable entity takes the weapon's damage (three times as
 * much in group 9), and its body, if asleep and not held or disabled, is woken and pushed along the shot. */
static void Tracer_DamageEntity(Tracer *t, Entity *hit, const Vec3 *dir, const Vec3 *hit_pos)
{
    const WeaponDamage *damage;
    RigidBody *body;
    UnitExt *unit;
    Vec3 impulse;

    hit->ext.base->shot_by = t->owner;
    if ((hit->state_flags & ENTITY_STATE_DAMAGEABLE) == 0u) {
        return;
    }

    body = hit->body;
    unit = hit->ext.unit;
    damage = WeaponDef_GetDamage(t->def, t->level);
    if (damage != NULL && (hit->state_flags & ENTITY_STATE_INVULNERABLE) == 0u) {
        Unit_NotifyAttacker(hit, t->owner);
        if (g_sceneIsGroup9 == 0u) {
            unit->health -= damage->damage;
        } else {
            unit->health -= 3 * damage->damage;
        }
        Unit_RumbleOnDamage(hit, damage->damage);
        hit->state_flags |= ENTITY_STATE_HIT;
        hit->hit_time = g_gameTime;
    }

    if ((body->flags & (RIGID_HELD | RIGID_DISABLED)) != 0u) {
        return;
    }
    if ((body->flags & RIGID_ASLEEP) != 0u) {
        hit->event_flags |= ENTITY_EVENT_MOVED;
    }
    body->flags &= ~RIGID_ASLEEP;

    /* A steered unit under player control is not pushed. */
    if ((hit->state_flags & ENTITY_STATE_STEERED) != 0u && UNIT_CONTROLLED(unit) != 0) {
        return;
    }
    impulse.x = dir->x * 2.5e-06f;
    impulse.y = dir->y * 2.5e-06f;
    impulse.z = dir->z * 2.5e-06f;
    RigidBody_ApplyImpulse(body, hit_pos, &impulse);
}

/* A tracer that hit an entity: damage and push it, then play the impact effect and sounds at the hit point.
 * A steered player unit also plays its hit sound at the end of the shot. */
static void Tracer_HitEntity(Tracer *t, Entity *hit, const Vec3 *dir, const Vec3 *hit_pos)
{
    const WeaponDef *def = t->def;
    s32 level = t->level;
    Transform fx_xf;
    Vec3 forward;
    Vec3 up = { 0.0f, 1.0f, 0.0f };
    s32 fx_id;
    s32 sound_id;

    Tracer_DamageEntity(t, hit, dir, hit_pos);

    t->start = t->xform.pos;
    t->end = *hit_pos;

    /* The effect faces back along the shot, with the world up as its up vector. */
    forward.x = -dir->x;
    forward.y = -dir->y;
    forward.z = -dir->z;
    Mat3_FromForwardUp(&fx_xf.rot, &forward, &up);
    Mat3_Transpose(&fx_xf.rot, &fx_xf.rot);
    fx_xf.pos = *hit_pos;

    fx_id = WeaponDef_GetImpactFx(def, level);
    if (fx_id != 0) {
        Tracer_SpawnEffect(fx_id, &fx_xf);
    }

    sound_id = WeaponDef_GetImpactSound(def, level);
    if (sound_id != 0 && g_worldSoundsMuted == 0u) {
        Tracer_PlaySound(sound_id, &t->end);
    }

    if ((hit->state_flags & ENTITY_STATE_STEERED) == 0u) {
        return;
    }
    if ((hit->state_flags & ENTITY_STATE_PLAYER) == 0u) {
        return;
    }
    sound_id = WeaponDef_GetHitSound(def, level);
    if (sound_id != 0) {
        Entity_PlaySoundVaried(hit, sound_id, &t->end);
    }
}

/* A tracer that hit nothing: the shot runs out to its full range along dir, and the expire effect and sound
 * play at the spot the shot reaches (relative to the tracer, as the original does). */
static void Tracer_RunOut(Tracer *t, const Vec3 *dir, f32 range)
{
    const WeaponDef *def = t->def;
    s32 level = t->level;
    Transform fx_xf;
    Vec3 offset;
    s32 fx_id;
    s32 sound_id;

    t->start = t->xform.pos;
    Mat3_SetScale(&fx_xf.rot, 1.0f);

    offset.x = dir->x * range;
    offset.y = dir->y * range;
    offset.z = dir->z * range;
    fx_xf.pos = offset;

    t->end.x = t->start.x + offset.x;
    t->end.y = t->start.y + offset.y;
    t->end.z = t->start.z + offset.z;

    fx_id = WeaponDef_GetExpireFx(def, level);
    if (fx_id != 0) {
        Tracer_SpawnEffect(fx_id, &fx_xf);
    }

    sound_id = WeaponDef_GetExpireSound(def, level);
    if (sound_id == 0) {
        return;
    }
    if (g_worldSoundsMuted != 0u) {
        return;
    }
    Tracer_PlaySound(sound_id, &fx_xf.pos);
}

/* Fires a tracer along its muzzle's column 2. The first entity on the ray takes the hit; failing that, the first
 * projectile is hit; with nothing hit, the shot runs out to its full range. */
void Tracer_Fire(Tracer *t)
{
    /* The ray query the grid walk fills in: the shot, then a GridQuery, then the projectile the cell test hit. */
    struct {
        Tracer *shot;
        Vec3 origin;
        Vec3 dir;
        f32 max_dist;
        f32 hit_dist;
        Vec3 hit_pos;
        u32 hit;
        u32 hit_projectile;
    } query;
    SpatialGrid *grid;
    Entity *hit;
    Projectile *proj;

    grid = g_world->mem.grid;
    grid->stamp++;

    query.shot = t;
    query.origin = t->xform.pos;
    query.dir.x = t->xform.rot.row[0].z;
    query.dir.y = t->xform.rot.row[1].z;
    query.dir.z = t->xform.rot.row[2].z;
    query.max_dist = WeaponDef_GetRange(t->def, t->level);
    query.hit_dist = query.max_dist;
    query.hit = 0u;
    query.hit_projectile = 0u;

    /* The original takes a second stamp from the grid here, after the range lookup. */
    grid->stamp++;
    Grid_WalkRayCells(&grid->min, &grid->cell_size, grid->dim_x, grid->dim_y,
                      query.origin.x, query.origin.y, query.origin.z,
                      query.dir.x, query.dir.y, query.dir.z,
                      grid->dim_z, GRID_CELL_TRACER, (GridQuery *)(void *)&query, query.max_dist);

    hit = (Entity *)(uintptr_t)query.hit;
    if (hit != NULL) {
        Tracer_HitEntity(t, hit, &query.dir, &query.hit_pos);
        return;
    }

    proj = (Projectile *)(uintptr_t)query.hit_projectile;
    if (proj != NULL) {
        Projectile_PlayImpactFx(proj, NULL, &query.hit_pos);
        Projectile_Free(proj);
        return;
    }

    Tracer_RunOut(t, &query.dir, query.max_dist);
}
