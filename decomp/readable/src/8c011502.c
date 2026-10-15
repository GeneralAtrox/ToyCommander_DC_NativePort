#include "game.h"

/* Effect position callback for a point on a rigid body: the transform of the body's point (or the body itself when
 * point < 0), written to out. Always reports success. */
s32 Effect_GetBodyPointTransform(Transform *out, const EffectBodyPoint *ref)
{
    const RigidBody *body = ref->body;
    s32 point = ref->point;

    RigidBody_GetPointTransform(out, body, point);
    return 1;
}
