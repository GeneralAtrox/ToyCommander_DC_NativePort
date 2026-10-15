#include "game.h"

/* Launches a projectile that was spawned pending: records the launch time, starts its launch effect and sounds,
 * gives it its launch velocity and beam, and puts it in the grid. Returns 0 (after freeing it) when the grid
 * refuses it. */
s32 Projectile_Launch(Projectile *p)
{
    Entity *owner = p->owner;
    RigidBody *owner_body = owner->body;
    const WeaponDef *def = p->def;
    s32 level = p->level;
    s32 kind;
    s32 launch_fx_id;
    s32 loop_sound_id;
    s32 lifetime;
    s32 mesh_id;
    /* Scratch frame: the identity matrix is built here, and its last row also holds the launch velocity and the
     * mesh offset (the original keeps them in its stack frame). */
    Mat3 scratch = {0};
    Vec3 *scratch_vec = &scratch.row[2];

    p->launch_time = g_gameTime;
    p->next_trail_time = g_gameTime;

    kind = WeaponDef_GetKind(def);
    if (kind == WEAPON_KIND_MISSILE || kind == WEAPON_KIND_BALLISTIC) {
        RigidBody_GetPointTransform(&p->xform, owner_body, p->point);
    } else if (kind == WEAPON_KIND_MINE) {
        Projectile_PlaceMine(owner, p);
    }
    p->prev_pos = p->xform.pos;

    launch_fx_id = WeaponDef_GetLaunchFx(def, level);
    if (launch_fx_id != 0) {
        const EffectDef *fx_def = World_GetEffectDef(launch_fx_id);

        Effect_Spawn(fx_def, 0u, &p->xform, owner_body, (u32)p->point, 0u, EFFECT_POS_BODY_POINT);
    }

    if ((p->flags & PROJECTILE_LAUNCH_SOUND) != 0) {
        s32 launch_sound_id = WeaponDef_GetLaunchSound(def, level);

        if (launch_sound_id != 0 && g_worldSoundsMuted == 0) {
            const SoundDef *sound_def = World_GetSoundDef(launch_sound_id);

            Sound_Play(sound_def, &p->xform.pos, NULL, NULL, 0.0f, 1);
        }
    }

    loop_sound_id = WeaponDef_GetLoopSound(def, level);
    if (loop_sound_id != 0) {
        const SoundDef *loop_def = World_GetSoundDef(loop_sound_id);

        p->loop_sound = Sound_Play(loop_def, &p->xform.pos, SOUND_POS_PROJECTILE, p, 0.0f, 0);
    }

    if ((p->flags & PROJECTILE_DYNAMICS) != 0) {
        const WeaponLaunch *launch = WeaponDef_GetLaunch(def, level);
        Vec3 zero = {0.0f, 0.0f, 0.0f};

        if (launch != NULL) {
            *scratch_vec = zero;
            scratch_vec->z = launch->speed;
            if ((owner->state_flags & ENTITY_STATE_MOTION_BODY) != 0) {
                scratch_vec->z = scratch_vec->z + sh4_fsqrt_rm(Vec3_LengthSq(&owner->body->dyn.velocity));
            }
            Mat3_MulVec3(&p->dyn.velocity, &p->xform.rot, scratch_vec);
            p->dyn.mass = launch->mass;
        } else {
            p->dyn.velocity = zero;
        }
        p->dyn.accel = zero;
        p->dyn.torque = zero;
        p->dyn.ang_velocity = zero;
    }

    if (WeaponDef_GetBeam(def, level) != NULL) {
        p->flags |= PROJECTILE_BEAM;
        p->beam = NULL;
        if ((p->flags & PROJECTILE_MISSILE) != 0) {
            p->flags |= PROJECTILE_SPIN;
            p->node_anims = p->anims;
            ProjectileNodeAnims_Init(p->anims);
        }
    }

    if (WeaponDef_GetTrail(def, level) != NULL) {
        p->flags |= PROJECTILE_TRAIL;
        p->next_trail_time = p->launch_time;
    }

    lifetime = WeaponDef_GetLifetime(def, level);
    if (lifetime > 0) {
        p->flags |= PROJECTILE_LIFETIME;
        p->expire_time = p->launch_time + (u32)lifetime;
    }

    mesh_id = WeaponDef_GetMeshId(def, level);
    if (mesh_id != 0) {
        p->mesh = World_GetMesh(mesh_id);
    }

    /* The mesh's offset (Mesh + 0x0c, a Vec3: not declared in Mesh) is rotated and added to the position. */
    p->node_flags = PROJECTILE_NODE_FLAGS;
    if (p->mesh != NULL) {
        Mat3_MulVec3(scratch_vec, &p->xform.rot, (const Vec3 *)((const u8 *)p->mesh + 0x0c));
        p->xform.pos.x = p->xform.pos.x + scratch_vec->x;
        p->xform.pos.y = p->xform.pos.y + scratch_vec->y;
        p->xform.pos.z = p->xform.pos.z + scratch_vec->z;
        p->node_flags |= PROJECTILE_NODE_OFFSET_ADDED;
    }

    Mat3_SetScale(&scratch, 1.0f);
    p->dyn.inv_inertia = scratch;
    p->dyn.inv_inertia_world = scratch;

    MeshNode_Update((MeshNode *)p, (u32)(uintptr_t)p->node_anims, MESH_UPDATE_A | MESH_UPDATE_B);
    g_world->mem.heap_cur = g_scratchCur;

    if (GridNode_Insert(&p->grid) == 0) {
        Projectile_Free(p);
        return 0;
    }

    if ((p->flags & PROJECTILE_BEAM) != 0) {
        const WeaponBeam *beam = WeaponDef_GetBeam(def, level);

        if (beam != NULL) {
            Vec3 *point_a_pos = &scratch.row[2];
            Vec3 *point_b_pos = &scratch.row[1];
            const EffectDef *beam_def;

            RigidBody_GetPointPos(point_a_pos, PROJECTILE_BODY(p), beam->point_a);
            RigidBody_GetPointPos(point_b_pos, PROJECTILE_BODY(p), beam->point_b);
            beam_def = World_GetEffectDef(beam->effect);
            p->beam = Effect_Spawn(beam_def, 0u, &p->xform, point_a_pos, (u32)(uintptr_t)point_b_pos, 0u, NULL);
        }
    }

    p->flags &= ~PROJECTILE_PENDING;
    return 1;
}
