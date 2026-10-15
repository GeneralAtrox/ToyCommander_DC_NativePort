#include "game.h"

/* Cross product a x b. */
static Vec3 Vec3_Cross(const Vec3 *a, const Vec3 *b)
{
    Vec3 c;

    c.x = a->y * b->z - a->z * b->y;
    c.y = a->z * b->x - a->x * b->z;
    c.z = a->x * b->y - a->y * b->x;
    return c;
}

/* sa * a - sb * b, component by component. */
static Vec3 Vec3_Lincomb(f32 sa, const Vec3 *a, f32 sb, const Vec3 *b)
{
    Vec3 out;

    out.x = sa * a->x - sb * b->x;
    out.y = sa * a->y - sb * b->y;
    out.z = sa * a->z - sb * b->z;
    return out;
}

/* Row i of S * I * S^T, where S is the skew matrix of r (S * v == r x v) and I is the body's world inverse inertia.
 * Row i of S * I * S^T is r x (row i of S * I). */
static Vec3 Contact_InertiaRow(const Vec3 *r, const RigidDynamics *dyn, s32 i)
{
    const Mat3 *inertia = &dyn->inv_inertia_world;
    Mat3 si;

    /* Row 0 of S is (0, -z, y), row 1 is (z, 0, -x), row 2 is (-y, x, 0). */
    si.row[0] = Vec3_Lincomb(r->y, &inertia->row[2], r->z, &inertia->row[1]);
    si.row[1] = Vec3_Lincomb(r->z, &inertia->row[0], r->x, &inertia->row[2]);
    si.row[2] = Vec3_Lincomb(r->x, &inertia->row[1], r->y, &inertia->row[0]);
    return Vec3_Cross(r, &si.row[i]);
}

/* Adds the inertia that a contact at offset r gives the body: k += S * I * S^T.
 * Each entry is computed from r and dyn when it is added, because k may overlap them. */
void RigidDyn_AddContactInertia(Mat3 *k, const Vec3 *r, const RigidDynamics *dyn)
{
    k->row[0].x += Contact_InertiaRow(r, dyn, 0).x;
    k->row[0].y += Contact_InertiaRow(r, dyn, 0).y;
    k->row[0].z += Contact_InertiaRow(r, dyn, 0).z;
    k->row[1].x += Contact_InertiaRow(r, dyn, 1).x;
    k->row[1].y += Contact_InertiaRow(r, dyn, 1).y;
    k->row[1].z += Contact_InertiaRow(r, dyn, 1).z;
    k->row[2].x += Contact_InertiaRow(r, dyn, 2).x;
    k->row[2].y += Contact_InertiaRow(r, dyn, 2).y;
    k->row[2].z += Contact_InertiaRow(r, dyn, 2).z;
}
