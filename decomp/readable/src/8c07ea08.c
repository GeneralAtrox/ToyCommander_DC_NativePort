#include "game.h"

/* Contact between two spheres: the normal runs from centre A to centre B, depth is the overlap past the
 * centre distance, and the point is centre A moved along the normal by depth. */
void Lib_SphereSphereContact(LibContact *out, const f32 *centerA, const f32 *centerB, f32 radiusA, f32 radiusB)
{
    const f32 degenerateLengthSq = 1.0e-4f;
    /* Both centres are read before anything is written, in case out overlaps them. */
    f32 deltaX = centerB[0] - centerA[0];
    f32 deltaY = centerB[1] - centerA[1];
    f32 deltaZ = centerB[2] - centerA[2];
    f32 lengthSq;
    f32 invLength;
    f32 distance;
    f32 depth;
    f32 baseX;
    f32 baseY;
    f32 baseZ;

    out->normal[0] = deltaX;
    out->normal[1] = deltaY;
    out->normal[2] = deltaZ;

    lengthSq = Vec3_LengthSq((const Vec3 *)out->normal);
    if (lengthSq < degenerateLengthSq) {
        /* Coincident centres: use the +X axis. The distance here is the squared length, as in the original. */
        out->normal[0] = 1.0f;
        out->normal[1] = 0.0f;
        out->normal[2] = 0.0f;
        distance = lengthSq;
    } else {
        invLength = sh4_fsrra(lengthSq);
        out->normal[0] = out->normal[0] * invLength;
        out->normal[1] = out->normal[1] * invLength;
        out->normal[2] = out->normal[2] * invLength;
        distance = lengthSq * invLength;
    }

    depth = (radiusA + radiusB) - distance;
    out->depth = depth;

    baseX = centerA[0];
    baseY = centerA[1];
    baseZ = centerA[2];
    out->point[0] = sh4_fmac(depth, out->normal[0], baseX);
    out->point[1] = sh4_fmac(depth, out->normal[1], baseY);
    out->point[2] = sh4_fmac(depth, out->normal[2], baseZ);
}
