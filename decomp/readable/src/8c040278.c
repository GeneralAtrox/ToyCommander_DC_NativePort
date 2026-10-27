#include "game.h"

/* Finds the entity the viewport's unit should lock onto: the active, non-halted entity on the shadow list that is
 * nearest the viewport's aim point on screen (within max_screen_dist_sq), within range of the eye, not on the
 * unit's team, and visible from the eye (the first thing the ray hits is it or nothing). */
Entity *Viewport_FindLockTarget(Viewport *vp, f32 max_screen_dist_sq, f32 range)
{
    GameWorld *world = g_world;
    Entity *followed;
    Vec3 point;
    ScreenPoint probe;
    Entity *best = NULL;
    Entity *candidate;
    Entity *hit;
    RigidBody *body;
    UnitExt *unit;
    s32 team;
    f32 aim_x;
    f32 aim_y;
    f32 range_sq;
    f32 best_dist_sq;
    f32 dist_sq;
    f32 screen_dist_sq;
    f32 dx;
    f32 dy;

    if (WORLD_SHADOW_COUNT(world) == 0) {
        return NULL;
    }
    followed = vp->followed;
    if (followed == NULL) {
        return NULL;
    }

    Projection_Apply(VIEWPORT_PROJ(vp));
    Camera_SetTransform(&vp->cam_xf);
    Vec3_Transform(&point, &g_viewTransform, &vp->aim_point);
    if (Camera_ProjectPoint(&probe, &point) == 0) {
        return NULL;
    }
    aim_x = probe.x;
    aim_y = probe.y;

    team = ENTITY_UNIT(followed)->team;
    range_sq = range * range;
    best_dist_sq = max_screen_dist_sq;

    for (candidate = WORLD_SHADOW_LIST(world); candidate != NULL;
         candidate = ENTITY_EXT_SHADOW_NEXT(candidate->ext.base)) {
        unit = ENTITY_UNIT(candidate);
        if ((candidate->state_flags & ENTITY_STATE_HALTED) != 0) {
            continue;
        }
        if ((candidate->state_flags & ENTITY_STATE_ACTIVE) == 0) {
            continue;
        }
        if (candidate == followed) {
            continue;
        }
        if (unit->lockable == 0) {
            continue;
        }
        if (unit->team == team) {
            continue;
        }

        body = candidate->body;
        Vec3_Diff(&point, &vp->eye, &body->xform.pos);
        dist_sq = Vec3_LengthSq(&point);
        if (!(range_sq > dist_sq)) {
            continue;
        }

        Vec3_Transform(&point, &g_viewTransform, &body->xform.pos);
        if (Camera_ProjectPoint(&probe, &point) == 0) {
            continue;
        }
        dx = aim_x - probe.x;
        dy = aim_y - probe.y;
        screen_dist_sq = sh4_fmac(dx, dx, dy * dy);
        if (!(best_dist_sq > screen_dist_sq)) {
            continue;
        }

        hit = Grid_RayHitEntity(followed, &vp->eye, &body->xform.pos, max_screen_dist_sq, range);
        if (hit != candidate && hit != NULL) {
            continue;
        }
        best_dist_sq = screen_dist_sq;
        best = candidate;
    }
    return best;
}
