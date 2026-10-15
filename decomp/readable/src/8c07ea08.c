#include "game.h"

/* Sphere-sphere contact. The normal is centerB - centerA, normalised; the depth is radiusA + radiusB less the
 * distance; the point is centerA moved by the depth along the normal. */
void Lib_SphereSphereContact(LibContact *out, const f32 *centerA, const f32 *centerB, f32 radiusA, f32 radiusB)
{
    const f32 k_thresh = 1.0e-6f;
    f32 *normal = out->normal;
    f32 diff[3];
    f32 center[3];
    f32 lengthSq;
    f32 invLen;
    f32 dist;
    f32 depth;
    s32 i;

    /* Both centres are read before anything is written, in case out overlaps them. */
    for (i = 0; i < 3; i++) {
        diff[i] = centerB[i] - centerA[i];
    }
    for (i = 0; i < 3; i++) {
        normal[i] = diff[i];
    }

    lengthSq = Vec3_LengthSq((const Vec3 *)normal);
    dist = lengthSq;

    if (lengthSq < k_thresh) {
        /* Coincident centres: use the fixed normal (1, 0, 0). Its distance stays the squared length. */
        normal[0] = 1.0f;
        normal[1] = 0.0f;
        normal[2] = 0.0f;
    } else {
        invLen = sh4_fsrra(lengthSq);
        for (i = 0; i < 3; i++) {
            normal[i] = normal[i] * invLen;
        }
        dist = lengthSq * invLen;
    }

    depth = (radiusA + radiusB) - dist;
    out->depth = depth;

    for (i = 0; i < 3; i++) {
        center[i] = centerA[i];
    }
    for (i = 0; i < 3; i++) {
        out->point[i] = center[i] + depth * normal[i];
    }
}
