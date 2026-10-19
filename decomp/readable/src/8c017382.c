#include "game.h"

/* a x b */
static Vec3 ProjUpd_Cross(const Vec3 *a, const Vec3 *b)
{
    Vec3 out;

    out.x = a->y * b->z - a->z * b->y;
    out.y = a->z * b->x - a->x * b->z;
    out.z = a->x * b->y - a->y * b->x;
    return out;
}

/* Turns a homing projectile toward its target while the target is not halted and the lock holds. */
static void ProjUpd_SteerToTarget(Projectile *p)
{
    RigidBody *target_body;
    s32 max_turn;

    if ((p->target->state_flags & ENTITY_STATE_HALTED) != 0) {
        p->flags &= ~PROJECTILE_HOMING;
        p->lock_player = NULL;
        p->target = NULL;
        return;
    }
    if (p->lock_player != NULL && (u32)(uintptr_t)p->target != p->lock_player->lock) {
        return;
    }
    target_body = p->target->body;
    if (p->level == WEAPON_LEVEL_MAX) {
        max_turn = (s32)(g_frameTicks * 8u + 1u);
    } else if (p->level == 2) {
        max_turn = (s32)(g_frameTicks * 6u + 1u);
    } else {
        max_turn = (s32)(g_frameTicks * 4u + 1u);
    }
    Transform_TurnToward(&p->xform, &p->dyn.velocity, &target_body->xform.pos, max_turn,
                         0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
}

/* Builds the orientation from the velocity (third row) and the normalized gravity-up vector, then
 * transposes it. up is the caller's scratch vector. */
static void ProjUpd_OrientToVelocity(Projectile *p, Vec3 *up)
{
    *up = p->gravity;
    Vec3_Normalize(up, up);
    p->xform.rot.row[2] = p->dyn.velocity;
    Vec3_NormalizeSafe(&p->xform.rot.row[2], &p->xform.rot.row[2]);
    p->xform.rot.row[0] = ProjUpd_Cross(&p->xform.rot.row[2], up);
    Vec3_NormalizeSafe(&p->xform.rot.row[0], &p->xform.rot.row[0]);
    p->xform.rot.row[1] = ProjUpd_Cross(&p->xform.rot.row[2], &p->xform.rot.row[0]);
    Vec3_NormalizeSafe(&p->xform.rot.row[1], &p->xform.rot.row[1]);
    Mat3_Transpose(&p->xform.rot, &p->xform.rot);
}

/* Spawns the trail effect every interval ticks. */
static void ProjUpd_UpdateTrail(Projectile *p)
{
    const WeaponTrail *trail;
    const EffectDef *def;

    if (g_gameTime <= p->next_trail_time) {
        return;
    }
    trail = WeaponDef_GetTrail(p->def, p->level);
    if (trail == NULL) {
        return;
    }
    p->next_trail_time += (u32)trail->interval;
    if (trail->effect == 0) {
        return;
    }
    def = World_GetEffectDef(trail->effect);
    Effect_Spawn(def, 0u, &p->xform, p, (u32)trail->point, p->seq,
                 (EffectPosFn)Effect_GetProjectilePointTransform);
}

/* Keeps a beam effect between the projectile's two body points. point_a is the caller's scratch vector. */
static void ProjUpd_UpdateBeam(Projectile *p, Vec3 *point_a, Vec3 *point_b)
{
    const WeaponBeam *beam_desc;

    beam_desc = WeaponDef_GetBeam(p->def, p->level);
    if (beam_desc == NULL) {
        return;
    }
    RigidBody_GetPointPos(point_a, PROJECTILE_BODY(p), beam_desc->point_a);
    RigidBody_GetPointPos(point_b, PROJECTILE_BODY(p), beam_desc->point_b);
    if (p->beam == NULL) {
        p->beam = Effect_Spawn(World_GetEffectDef(beam_desc->effect), 0u, &p->xform,
                               point_a, (u32)(uintptr_t)point_b, 0u, NULL);
    } else {
        Beam_Update(p->beam, point_a, point_b);
    }
}

/* Nonzero when the body did not move during this frame's integration. */
static s32 ProjUpd_AtPrevPos(const Projectile *p)
{
    return p->xform.pos.x == p->prev_pos.x
        && p->xform.pos.y == p->prev_pos.y
        && p->xform.pos.z == p->prev_pos.z;
}

/* A projectile that moved is swept along its move through the grid. Returns the next projectile in the list. */
static Projectile *ProjUpd_SweepMove(GameWorld *world, Projectile *p)
{
    Vec3 delta;
    GridQuery query;
    SpatialGrid *grid;
    f32 len_sq;
    f32 inv_len;
    f32 move_len;

    world->mem.grid->stamp++;
    delta.x = p->xform.pos.x - p->prev_pos.x;
    delta.y = p->xform.pos.y - p->prev_pos.y;
    delta.z = p->xform.pos.z - p->prev_pos.z;
    len_sq = Vec3_LengthSq(&delta);
    inv_len = sh4_fsrra(len_sq);
    move_len = len_sq * inv_len;

    query.ignore = (Entity *)p;
    query.origin = p->prev_pos;
    query.dir.x = delta.x * inv_len;
    query.dir.y = delta.y * inv_len;
    query.dir.z = delta.z * inv_len;
    query.max_dist = move_len;
    query.hit_dist = move_len;
    query.hit = 0u;

    world->mem.grid->stamp++;
    grid = world->mem.grid;
    Grid_WalkRayCells(&grid->min, &grid->cell_size, grid->dim_x, grid->dim_y,
                      query.origin.x, query.origin.y, query.origin.z,
                      query.dir.x, query.dir.y, query.dir.z,
                      grid->dim_z, Projectile_TestCell, &query, query.max_dist);

    if (query.hit != 0u) {
        Vec3 hit_pos[2];

        p->xform.pos = query.hit_pos;
        hit_pos[0] = query.hit_pos;
        hit_pos[1] = query.dir;
        return Projectile_Hit(p, (Entity *)(uintptr_t)query.hit, &hit_pos[0]);
    }
    if (GridNode_Update(&p->grid) != 0) {
        return p->next;
    }
    return Projectile_Free(p);
}

/* Updates every projectile in the pool once per frame, in list order: launch or expire, then motion,
 * homing and orientation, animation, trail and beam, zones, and the hit sweep. */
void Projectiles_Update(void)
{
    GameWorld *world = g_world;
    WorldPool *pool = &world->mem.pool_a;
    Projectile *p;
    Vec3 scratch;   /* the up vector while orienting, then a beam's first point (one stack slot in the original) */
    Vec3 point_b;

    if (pool->used == 0) {
        return;
    }
    g_scratchCur = world->mem.heap_cur;
    p = (Projectile *)pool->active;
    while (p != NULL) {
        if ((p->flags & PROJECTILE_PENDING) != 0) {
            if (Projectile_Launch(p) != 0) {
                p = p->next;
            }
            continue;
        }
        if ((p->flags & PROJECTILE_LIFETIME) != 0 && g_gameTime >= p->expire_time) {
            Projectile_PlayExpireFx(p);
            p = Projectile_Free(p);
            continue;
        }
        if ((p->flags & PROJECTILE_DYNAMICS) != 0) {
            p->prev_pos = p->xform.pos;
            if ((p->flags & PROJECTILE_HOMING) != 0) {
                ProjUpd_SteerToTarget(p);
            }
            RigidDynamics_Integrate(&p->dyn, &p->xform);
            if ((p->flags & PROJECTILE_ORIENT) != 0) {
                ProjUpd_OrientToVelocity(p, &scratch);
            }
        }
        if ((p->flags & PROJECTILE_SPIN) != 0) {
            p->anims[1].spin = (s16)(u16)(p->anims[1].spin + PROJECTILE_SPIN_RATE * g_frameTicks);
        }
        MeshNode_Update((MeshNode *)p, (u32)(uintptr_t)p->node_anims, PROJECTILE_NODE_ANIMS);
        world->mem.heap_cur = g_scratchCur;
        if ((p->flags & PROJECTILE_TRAIL) != 0) {
            ProjUpd_UpdateTrail(p);
        }
        if ((p->flags & PROJECTILE_BEAM) != 0) {
            ProjUpd_UpdateBeam(p, &scratch, &point_b);
        }
        Projectile_UpdateZones(p);
        if ((p->flags & PROJECTILE_DYNAMICS) != 0 && !ProjUpd_AtPrevPos(p)) {
            p = ProjUpd_SweepMove(world, p);
        } else {
            p = p->next;
        }
    }
}
