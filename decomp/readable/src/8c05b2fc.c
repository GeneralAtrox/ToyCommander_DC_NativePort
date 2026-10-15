#include "game.h"

/* Pushes two touching bodies apart by the contact depth, each in proportion to the other's mass, then applies
 * the contact impulse with the averaged restitution and friction (each clamped to 1). */
void Contact_ResolveBodies(Contact *c, RigidBody *a, RigidBody *b)
{
    /* Each holds the body's push first, then the contact point's offset from that body's centre. */
    Vec3 a_offset;
    Vec3 b_offset;
    Vec3 separation;
    f32 restitution;
    f32 friction;
    f32 mass_sum_inv;
    f32 mass_share_b;

    restitution = (a->restitution + b->restitution) * 0.5f;
    friction = (a->friction + b->friction) * 0.5f;
    if (restitution > 1.0f) {
        restitution = 1.0f;
    }
    if (friction > 1.0f) {
        friction = 1.0f;
    }

    ContactVec_Scale(&separation, &c->normal, c->depth);

    mass_sum_inv = 1.0f / (a->dyn.mass + b->dyn.mass);
    mass_share_b = b->dyn.mass * mass_sum_inv;
    ContactVec_Scale(&a_offset, &separation, mass_share_b);
    ContactVec_Scale(&b_offset, &separation, -(b->dyn.mass * mass_sum_inv));
    Transform_Translate(&a->xform, &a_offset);
    Transform_Translate(&b->xform, &b_offset);

    ContactVec_Sub(&a_offset, &c->point, &a->xform.pos);
    ContactVec_Sub(&b_offset, &c->point, &b->xform.pos);

    Contact_ApplyImpulse2(c->impulse_data, a, &a_offset, b, restitution, friction,
                          0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                          &b_offset, &c->normal);
}
