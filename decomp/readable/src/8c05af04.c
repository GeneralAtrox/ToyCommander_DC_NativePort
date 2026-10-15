#include "game.h"

/* The bits of a float, returned as the result when the bodies are separating. */
static u32 f32_bits(f32 v)
{
    union {
        f32 f;
        u32 u;
    } x;

    x.f = v;
    return x.u;
}

static Vec3 vec3_add(const Vec3 *a, const Vec3 *b)
{
    Vec3 out;

    out.x = a->x + b->x;
    out.y = a->y + b->y;
    out.z = a->z + b->z;
    return out;
}

static Vec3 vec3_sub(const Vec3 *a, const Vec3 *b)
{
    Vec3 out;

    out.x = a->x - b->x;
    out.y = a->y - b->y;
    out.z = a->z - b->z;
    return out;
}

static Vec3 vec3_scale(const Vec3 *v, f32 scale)
{
    Vec3 out;

    out.x = v->x * scale;
    out.y = v->y * scale;
    out.z = v->z * scale;
    return out;
}

static Vec3 vec3_cross(const Vec3 *a, const Vec3 *b)
{
    Vec3 out;

    out.x = a->y * b->z - a->z * b->y;
    out.y = a->z * b->x - a->x * b->z;
    out.z = a->x * b->y - a->y * b->x;
    return out;
}

/* Velocity of the body point at offset r: linear velocity plus spin crossed with r. */
static Vec3 body_point_velocity(const RigidDynamics *dyn, const Vec3 *r)
{
    Vec3 spin = vec3_cross(&dyn->ang_velocity, r);

    return vec3_add(&dyn->velocity, &spin);
}

/* Applies a contact impulse between two bodies along the contact normal. The impulse is written to data (a Vec3)
 * and added to a's velocity and momentum, subtracted from b's. Returns data, or the bits of the approach speed
 * when the bodies are not approaching. */
u32 Contact_ApplyImpulse2(void *data, RigidBody *a, const Vec3 *rel_a, RigidBody *b, f32 restitution, f32 friction, f32 unused_fr6, f32 unused_fr7, f32 unused_fr8, f32 unused_fr9, f32 unused_fr10, f32 unused_fr11, const Vec3 *rel_b, const Vec3 *normal)
{
    Vec3 *impulse = (Vec3 *)data;
    /* inverse masses in 1e6 units (RIGID_IMPULSE_MASS_SCALE) */
    f32 inv_mass_a = 1000000.0f / a->dyn.mass;
    f32 inv_mass_b = 1000000.0f / b->dyn.mass;
    f32 inv_mass_max;
    f32 restitution_factor = -1.0f - restitution;
    f32 friction_factor = friction - 1.0f;
    /* The stack slots are shared as the original shares them: basis becomes the inverse of k, rel_vel becomes the
     * impulse direction q and then the torque on a, tmp_vec becomes the scaled impulse for b and then the torque
     * on b. */
    Mat3 basis;
    Mat3 k;
    Vec3 point_vel_a;
    Vec3 point_vel_b;
    Vec3 rel_vel;
    Vec3 tmp_vec;
    Vec3 ja;
    f32 normal_speed;

    (void)unused_fr6;
    (void)unused_fr7;
    (void)unused_fr8;
    (void)unused_fr9;
    (void)unused_fr10;
    (void)unused_fr11;

    Mat3_FromForward(&basis, normal, inv_mass_b, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    Mat3_SetScale(&k, inv_mass_a + inv_mass_b);
    RigidDyn_AddContactInertia(&k, rel_a, &b->dyn);
    RigidDyn_AddContactInertia(&k, rel_b, &a->dyn);

    point_vel_a = body_point_velocity(&a->dyn, rel_a);
    point_vel_b = body_point_velocity(&b->dyn, rel_b);
    rel_vel = vec3_sub(&point_vel_a, &point_vel_b);
    normal_speed = Vec3_Dot(&rel_vel, normal);
    if (!(normal_speed > 0.0f)) {
        return f32_bits(normal_speed);
    }

    Mat3_MulVec3(&tmp_vec, &basis, &rel_vel);
    Mat3_ScaleRows(&basis, &basis, &tmp_vec);

    /* rel_vel = q = (row 0 + row 1) * friction_factor + row 2 * restitution_factor */
    rel_vel.x = (basis.row[0].x + basis.row[1].x) * friction_factor + basis.row[2].x * restitution_factor;
    rel_vel.y = (basis.row[0].y + basis.row[1].y) * friction_factor + basis.row[2].y * restitution_factor;
    rel_vel.z = (basis.row[0].z + basis.row[1].z) * friction_factor + basis.row[2].z * restitution_factor;

    Mat3_Invert(&basis, &k, (basis.row[0].z + basis.row[1].z) * friction_factor, 0.0f);
    Mat3_MulVec3(impulse, &basis, &rel_vel);

    ja = vec3_scale(impulse, inv_mass_a);
    a->dyn.velocity = vec3_add(&a->dyn.velocity, &ja);
    tmp_vec = vec3_scale(impulse, inv_mass_b);
    ContactVec_Sub(&b->dyn.velocity, &b->dyn.velocity, &tmp_vec);

    ContactVec_Cross(&rel_vel, rel_a, impulse);
    ContactVec_AddTo(&a->dyn.ang_momentum, &rel_vel);
    ContactVec_Cross(&tmp_vec, rel_b, impulse);
    ContactVec_Sub(&b->dyn.ang_momentum, &b->dyn.ang_momentum, &tmp_vec);

    Mat3_MulVec3(&a->dyn.ang_velocity, &a->dyn.inv_inertia_world, &a->dyn.ang_momentum);
    Mat3_MulVec3(&b->dyn.ang_velocity, &b->dyn.inv_inertia_world, &b->dyn.ang_momentum);

    inv_mass_max = inv_mass_a > inv_mass_b ? inv_mass_a : inv_mass_b;
    return (u32)(uintptr_t)ContactVec_Scale(impulse, impulse, inv_mass_max);
}
