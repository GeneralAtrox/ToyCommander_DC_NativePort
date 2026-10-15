#include "game.h"

/* Returns 1 when the target is within range of the viewport's unit, projects inside the viewport's screen
 * rectangle, and the first ray from the eye toward it hits nothing but the target (or nothing at all). */
s32 Viewport_CanSeeEntity(Viewport *vp, Entity *target, f32 range)
{
    RigidBody *viewer_body;
    RigidBody *target_body;
    Vec3 offset;
    ScreenPoint screen;
    f32 range_sq;
    f32 dist_sq;
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
    Entity *hit;

    viewer_body = VIEWPORT_ENTITY(vp)->body;
    target_body = target->body;

    Vec3_Diff(&offset, &viewer_body->xform.pos, &target_body->xform.pos);
    range_sq = range * range;
    dist_sq = Vec3_LengthSq(&offset);
    /* Negated so that a NaN distance also rejects the target. */
    if (!(range_sq > dist_sq)) {
        return 0;
    }

    /* offset is reused here for the target's position in view space. */
    Vec3_Transform(&offset, &g_viewTransform, &target_body->xform.pos);
    if (!Camera_ProjectPoint(&screen, &offset)) {
        return 0;
    }

    left = VIEWPORT_SCREEN_X(vp);
    top = VIEWPORT_SCREEN_Y(vp);
    right = left + VIEWPORT_SCREEN_W(vp);
    bottom = top + VIEWPORT_SCREEN_H(vp);
    if ((f32)left > screen.x || screen.x > (f32)right) {
        return 0;
    }
    if ((f32)top > screen.y || screen.y > (f32)bottom) {
        return 0;
    }

    hit = Grid_RayHitEntity(VIEWPORT_ENTITY(vp), VIEWPORT_EYE(vp), &target_body->xform.pos, 0.0f, 0.0f);
    if (hit == target || hit == 0) {
        return 1;
    }
    return 0;
}
