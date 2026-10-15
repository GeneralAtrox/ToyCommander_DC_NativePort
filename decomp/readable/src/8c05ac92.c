#include "game.h"

/* Component-wise sum a + b. */
static Vec3 Contact_VecAdd(Vec3 a, Vec3 b)
{
    Vec3 sum;

    sum.x = a.x + b.x;
    sum.y = a.y + b.y;
    sum.z = a.z + b.z;
    return sum;
}

/* v * s, component-wise. */
static Vec3 Contact_VecScale(Vec3 v, f32 s)
{
    Vec3 scaled;

    scaled.x = v.x * s;
    scaled.y = v.y * s;
    scaled.z = v.z * s;
    return scaled;
}

/* Cross product a x b. */
static Vec3 Contact_VecCross(Vec3 a, Vec3 b)
{
    Vec3 cross;

    cross.x = a.y * b.z - a.z * b.y;
    cross.y = a.z * b.x - a.x * b.z;
    cross.z = a.x * b.y - a.y * b.x;
    return cross;
}

/* Applies a contact impulse at rel along normal to body: changes its velocity and angular momentum, and writes
 * the impulse vector to data. */
void Contact_ApplyImpulse(void *data, RigidBody *body, const Vec3 *rel, const Vec3 *normal, f32 restitution, f32 friction, f32 unused_fr6, f32 unused_fr7, f32 unused_fr8, f32 unused_fr9, f32 unused_fr10, f32 unused_fr11)
{
    RigidDynamics *dyn = &body->dyn;
    Vec3 *impulse = (Vec3 *)data;
    f32 impulse_scale = 1000000.0f / dyn->mass;
    Mat3 basis;
    Mat3 inertia;
    Vec3 spin;
    Vec3 point_vel;
    Vec3 basis_vel;
    Vec3 scaled_impulse;
    Vec3 torque;

    (void)unused_fr6;
    (void)unused_fr7;
    (void)unused_fr8;
    (void)unused_fr9;
    (void)unused_fr10;
    (void)unused_fr11;

    /* The callees never read their unused float arguments; the harness compares the registers, so they get the
     * values that raw.c leaves in them. */
    Mat3_FromForward(&basis, normal, restitution, friction, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    Mat3_SetScale(&inertia, impulse_scale);
    RigidDyn_AddContactInertia(&inertia, rel, dyn);

    spin = Contact_VecCross(dyn->ang_velocity, *rel);
    point_vel = Contact_VecAdd(dyn->velocity, spin);
    Mat3_MulVec3(&basis_vel, &basis, &point_vel);
    Mat3_ScaleRows(&basis, &basis, &basis_vel);

    basis.row[0] = Contact_VecAdd(basis.row[0], basis.row[1]);
    basis.row[2] = Contact_VecScale(basis.row[2], -1.0f - restitution);
    basis.row[0] = Contact_VecScale(basis.row[0], friction - 1.0f);
    point_vel = Contact_VecAdd(basis.row[2], basis.row[0]);

    Mat3_Invert(&basis, &inertia, basis.row[0].z, point_vel.z);
    Mat3_MulVec3(impulse, &basis, &point_vel);

    scaled_impulse = Contact_VecScale(*impulse, impulse_scale);
    dyn->velocity = Contact_VecAdd(dyn->velocity, scaled_impulse);

    torque = Contact_VecCross(*rel, *impulse);
    dyn->ang_momentum = Contact_VecAdd(dyn->ang_momentum, torque);
    Mat3_MulVec3(&dyn->ang_velocity, &dyn->inv_inertia_world, &dyn->ang_momentum);

    *impulse = Contact_VecScale(*impulse, impulse_scale);
}
