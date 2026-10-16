#include "game.h"

/* out = a x b */
static void Projectile_Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    Vec3 r;

    r.x = a->y * b->z - a->z * b->y;
    r.y = a->z * b->x - a->x * b->z;
    r.z = a->x * b->y - a->y * b->x;
    *out = r;
}

/* True when the projectile did not move during the last step. */
static s32 Projectile_AtPrevPos(const Projectile *p)
{
    return p->xform.pos.x == p->prev_pos.x
        && p->xform.pos.y == p->prev_pos.y
        && p->xform.pos.z == p->prev_pos.z;
}

/* Turns a homing projectile toward its target. The target is dropped when it is halted, or when the owner's
 * player has locked onto another entity. */
static void Projectile_Home(Projectile *p)
{
    Entity *target;
    Player *player;
    u32 turn_rate;

    target = p->target;
    if (target->state_flags & ENTITY_STATE_HALTED) {
        p->flags &= ~PROJECTILE_HOMING;
        p->lock_player = NULL;
        p->target = NULL;
        return;
    }
    player = p->lock_player;
    if (player != NULL && player->lock != (u32)(uintptr_t)target) {
        return;
    }
    if (p->level == WEAPON_LEVEL_MAX) {
        turn_rate = g_frameTicks * 8u + 1u;
    } else if (p->level == 2) {
        turn_rate = g_frameTicks * 6u + 1u;
    } else {
        turn_rate = g_frameTicks * 4u + 1u;
    }
    Transform_TurnToward(&p->xform, &p->dyn.velocity, &target->body->xform.pos, (s32)turn_rate,
                         0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
}

/* Points a projectile along its velocity: row 2 is the velocity, row 0 is right of it and up (from gravity),
 * row 1 completes the frame. The rows are then transposed into the rotation. */
static void Projectile_Orient(Projectile *p, Vec3 *up)
{
    *up = p->gravity;
    Vec3_Normalize(up, up);
    p->xform.rot.row[2] = p->dyn.velocity;
    Vec3_NormalizeSafe(&p->xform.rot.row[2], &p->xform.rot.row[2]);
    Projectile_Cross(&p->xform.rot.row[0], &p->xform.rot.row[2], up);
    Vec3_NormalizeSafe(&p->xform.rot.row[0], &p->xform.rot.row[0]);
    Projectile_Cross(&p->xform.rot.row[1], &p->xform.rot.row[2], &p->xform.rot.row[0]);
    Vec3_NormalizeSafe(&p->xform.rot.row[1], &p->xform.rot.row[1]);
    Mat3_Transpose(&p->xform.rot, &p->xform.rot);
}

/* Sweeps a moving projectile along the way it moved this step: a hit ends it, otherwise its grid node is
 * refreshed. Returns the projectile the loop continues with. */
static Projectile *Projectile_Sweep(Projectile *p)
{
    GameWorld *world;
    SpatialGrid *grid;
    GridQuery q;
    Vec3 delta;
    f32 len_sq;
    f32 inv_len;
    Vec3 hit_pos;

    world = g_world;
    grid = world->mem.grid;
    grid->stamp++;
    delta.x = p->xform.pos.x - p->prev_pos.x;
    delta.y = p->xform.pos.y - p->prev_pos.y;
    delta.z = p->xform.pos.z - p->prev_pos.z;
    len_sq = Vec3_LengthSq(&delta);
    inv_len = sh4_fsrra(len_sq);
    /* the original advances the stamp a second time before the walk */
    grid->stamp++;

    q.ignore = (Entity *)p;
    q.origin = p->prev_pos;
    q.dir.x = delta.x * inv_len;
    q.dir.y = delta.y * inv_len;
    q.dir.z = delta.z * inv_len;
    q.max_dist = len_sq * inv_len;
    q.hit_dist = q.max_dist;
    q.hit = 0;
    Grid_WalkRayCells(&grid->min, &grid->cell_size, grid->dim_x, grid->dim_y,
                      q.origin.x, q.origin.y, q.origin.z, q.dir.x, q.dir.y, q.dir.z,
                      grid->dim_z, Projectile_TestCell, &q, q.max_dist);
    if (q.hit == 0) {
        if (GridNode_Update(&p->grid) != 0) {
            return p->next;
        }
        return Projectile_Free(p);
    }
    p->xform.pos = q.hit_pos;
    hit_pos = q.hit_pos;
    Projectile_Hit(p, (Entity *)(uintptr_t)q.hit, &hit_pos);
    return NULL;
}

/* Updates every live projectile: launches pending ones, frees expired ones, moves and orients the moving ones,
 * updates their meshes, trails and beams, and sweeps their path for a hit. */
void Projectiles_Update(void)
{
    GameWorld *world;
    Projectile *p;
    const WeaponTrail *trail;
    const WeaponBeam *beam;
    Vec3 scratch;   /* the gravity direction while orienting, then a beam's start point */
    Vec3 to;

    world = g_world;
    if (world->mem.pool_a.used == 0) {
        return;
    }
    g_scratchCur = world->mem.heap_cur;
    p = (Projectile *)world->mem.pool_a.active;
    while (p != NULL) {
        if (p->flags & PROJECTILE_PENDING) {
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

        if (p->flags & PROJECTILE_DYNAMICS) {
            p->prev_pos = p->xform.pos;
            if (p->flags & PROJECTILE_HOMING) {
                Projectile_Home(p);
            }
            RigidDynamics_Integrate(&p->dyn, &p->xform);
            if (p->flags & PROJECTILE_ORIENT) {
                Projectile_Orient(p, &scratch);
            }
        }

        if (p->flags & PROJECTILE_SPIN) {
            p->anims[1].spin = (s16)((u32)p->anims[1].spin + PROJECTILE_SPIN_RATE * g_frameTicks);
        }
        MeshNode_Update((MeshNode *)p, (u32)(uintptr_t)p->node_anims, PROJECTILE_NODE_ANIMS);
        g_world->mem.heap_cur = g_scratchCur;

        if ((p->flags & PROJECTILE_TRAIL) != 0 && g_gameTime > p->next_trail_time) {
            trail = WeaponDef_GetTrail(p->def, p->level);
            if (trail != NULL) {
                p->next_trail_time += (u32)trail->interval;
                if (trail->effect != 0) {
                    Effect_Spawn(World_GetEffectDef(trail->effect), 0, &p->xform, p,
                                 (u32)trail->point, p->seq, Effect_GetProjectilePointTransform);
                }
            }
        }

        if (p->flags & PROJECTILE_BEAM) {
            beam = WeaponDef_GetBeam(p->def, p->level);
            if (beam != NULL) {
                RigidBody_GetPointPos(&scratch, PROJECTILE_BODY(p), beam->point_a);
                RigidBody_GetPointPos(&to, PROJECTILE_BODY(p), beam->point_b);
                if (p->beam != NULL) {
                    Beam_Update(p->beam, &scratch, &to);
                } else {
                    p->beam = Effect_Spawn(World_GetEffectDef(beam->effect), 0, &p->xform, &scratch,
                                           (u32)(uintptr_t)&to, 0, NULL);
                }
            }
        }

        Projectile_UpdateZones(p);
        if ((p->flags & PROJECTILE_DYNAMICS) != 0 && !Projectile_AtPrevPos(p)) {
            p = Projectile_Sweep(p);
        } else {
            p = p->next;
        }
    }
}
