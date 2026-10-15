#include "game.h"

/* Nonzero when p lies outside the grid's bounds. The comparisons keep the original's operand order, so a NaN
 * coordinate counts as inside. */
static s32 point_outside_grid(const Vec3 *p, const SpatialGrid *grid)
{
    if (grid->min.x > p->x) {
        return 1;
    }
    if (grid->min.y > p->y) {
        return 1;
    }
    if (grid->min.z > p->z) {
        return 1;
    }
    if (p->x > grid->max.x) {
        return 1;
    }
    if (p->y > grid->max.y) {
        return 1;
    }
    if (p->z > grid->max.z) {
        return 1;
    }
    return 0;
}

/* Predicts where a shot from a weapon slot lands. The shot is simulated as a ballistic projectile launched from a
 * point of the shooter's body, and the first grid hit (or the last point before the grid's edge) goes to out. */
void Weapon_PredictImpact(Vec3 *out, Entity *shooter, s32 point, const WeaponSlot *slot)
{
    RigidBody *body = shooter->body;
    EntityExtBase *ext = shooter->ext.base;
    BallisticState state;
    Vec3 start;
    Vec3 launch_dir;
    const WeaponLaunch *launch;
    const SpatialGrid *grid;

    RigidBody_GetPointTransform(&state.xf, body, point);
    start = state.xf.pos;

    launch = WeaponDef_GetLaunch(slot->enabled, slot->level);
    if (launch == NULL) {
        *out = start;
        return;
    }

    /* Launch velocity: the weapon's speed along the launch point's forward axis, plus the body's velocity. */
    launch_dir.x = 0.0f;
    launch_dir.y = 0.0f;
    launch_dir.z = launch->speed;
    Mat3_MulVec3(&state.velocity, &state.xf.rot, &launch_dir);
    state.velocity.x = state.velocity.x + body->dyn.velocity.x;
    state.velocity.y = state.velocity.y + body->dyn.velocity.y;
    state.velocity.z = state.velocity.z + body->dyn.velocity.z;

    state.accel.x = 0.0f;
    state.accel.y = 0.0f;
    state.accel.z = 0.0f;
    state.gravity_scale = launch->mass * 0.01f;
    state.gravity.x = ext->accel_dir.x * ext->accel_scale;
    state.gravity.y = ext->accel_dir.y * ext->accel_scale;
    state.gravity.z = ext->accel_dir.z * ext->accel_scale;

    for (;;) {
        Ballistic_Simulate(out, &state);

        grid = g_world->mem.grid;
        if (point_outside_grid(out, grid)) {
            *out = start;
            return;
        }

        if (Grid_Raycast(out, shooter, &state.xf.pos, out, 0.0f, 0.0f) != 0) {
            return;
        }
        state.xf.pos = *out;
    }
}
