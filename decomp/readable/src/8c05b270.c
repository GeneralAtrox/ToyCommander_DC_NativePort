#include "game.h"

/* RigidBody has no restitution/friction fields in s29.h yet: they sit at 0x4c and 0x50. */
static f32 Body_ReadCoefficient(const RigidBody *body, u32 offset)
{
    return *(const f32 *)((const u8 *)body + offset);
}

/* Average of one coefficient over the two bodies, clamped to 1. */
static f32 Contact_MixCoefficient(const RigidBody *body, const RigidBody *other, u32 offset)
{
    f32 mixed = Body_ReadCoefficient(body, offset) + Body_ReadCoefficient(other, offset);

    mixed = mixed * 0.5f;
    if (mixed > 1.0f) {
        mixed = 1.0f;
    }
    return mixed;
}

/* Pushes the body out of the contact along its normal, then applies the contact impulse to it. */
void Contact_ResolveBody(Contact *c, RigidBody *body, const RigidBody *other)
{
    f32 restitution;
    f32 friction;
    Vec3 correction;
    Vec3 rel;

    restitution = Contact_MixCoefficient(body, other, 0x4c);
    friction = Contact_MixCoefficient(body, other, 0x50);

    ContactVec_Scale(&correction, &c->normal, c->depth);
    ContactVec_Sub(&rel, &c->point, &body->xform.pos);
    Transform_Translate(&body->xform, &correction);

    /* The unused float arguments are passed as zero. */
    Contact_ApplyImpulse(c->impulse_data, body, &rel, &c->normal,
                         restitution, friction, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
}
