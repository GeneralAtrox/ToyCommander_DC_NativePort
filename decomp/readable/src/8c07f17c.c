#include "game.h"

/* 1 if x is negative, else 0. A denormal counts as zero (FPSCR.DN=1), so it is not negative. */
static u32 is_negative(f32 x)
{
    f32 y = x;
    if (y < 1.17549435e-38f && y > -1.17549435e-38f) {
        y = 0.0f;
    }
    return (0.0f > y) ? 1u : 0u;
}

/* 1 when the accumulated vector (point - corner) is on the inner side of the face with this normal. */
static u32 is_inside_face(const Vec3 *normal)
{
    return is_negative(VecAcc_Dot(normal));
}

/* Checks three faces of the box, all measured from one corner. */
static u32 is_inside_corner_faces(const Vec3 *point, const Vec3 *corner, const Vec3 *normals)
{
    VecAcc_Load(point);
    VecAcc_Sub(corner);
    if (is_inside_face(normals) == 0u) {
        return 0;
    }
    if (is_inside_face(normals + 1) == 0u) {
        return 0;
    }
    if (is_inside_face(normals + 2) == 0u) {
        return 0;
    }
    return 1;
}

/* 1 when the point is inside the box: the first three face normals are measured from corners[0] and the other
 * three from corners[6] (the opposite corner). */
u32 Lib_BoxContainsPoint(const f32 *point, const f32 *corners, const f32 *normals)
{
    const Vec3 *pointVec = (const Vec3 *)point;
    const Vec3 *cornerVec = (const Vec3 *)corners;
    const Vec3 *normalVec = (const Vec3 *)normals;

    if (is_inside_corner_faces(pointVec, cornerVec, normalVec) == 0u) {
        return 0;
    }
    return is_inside_corner_faces(pointVec, cornerVec + 6, normalVec + 3);
}
