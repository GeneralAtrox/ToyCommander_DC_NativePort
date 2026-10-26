#include "game.h"

/* Depth of the sphere centre behind a face: dot(planePoint - centre, outNormal). */
static f32 HitDepth(const f32 *center, const f32 *planePoint, const f32 *outNormal)
{
    f32 centerDot = Vec3_Dot((const Vec3 *)center, (const Vec3 *)outNormal);
    f32 planeDot = Vec3_Dot((const Vec3 *)planePoint, (const Vec3 *)outNormal);

    return centerDot - planeDot;
}

/* Contact on a face at the given depth: the point lies halfway into the gap, the depth is the sphere's
 * radius plus the face depth. */
static void SetFaceContact(LibContact *out, const f32 *center, f32 radius, f32 depth)
{
    Lib_Vec3AddScaled(out->point, center, out->normal, (radius - depth) * 0.5f);
    out->depth = radius + depth;
}

/* Copies a Vec3 word by word, as bits (a denormal component is kept as it is). */
static void CopyVec3Bits(f32 *dst, const f32 *src)
{
    u32 i;

    for (i = 0u; i < 3u; i++) {
        *(u32 *)&dst[i] = *(const u32 *)&src[i];
    }
}

/* Sphere against a box: a centre inside the box is pushed out through its nearest face; outside, the first
 * face whose quad holds the centre gives the contact; otherwise the nearest box edge does. */
void Lib_SphereBoxContact(LibContact *out, const f32 *center, const f32 *corners, const f32 *normals, f32 radius)
{
    /* Per face: the plane's corner, and the four corners of its quad (the order the quad test takes them). */
    const u32 planeCorner[LIB_BOX_FACES] = {0, 4, 4, 3, 1, 7};
    const u32 quad[LIB_BOX_FACES][LIB_QUAD_CORNERS] = {
        {0, 1, 2, 3}, {4, 5, 1, 0}, {4, 0, 3, 7}, {3, 2, 6, 7}, {1, 5, 6, 2}, {7, 6, 5, 4}};
    /* The 12 box edges. */
    const u32 edge[LIB_BOX_EDGES][2] = {
        {0, 1}, {1, 2}, {2, 3}, {3, 0}, {4, 5}, {5, 6},
        {6, 7}, {7, 4}, {4, 0}, {3, 7}, {2, 6}, {1, 5}};
    const Vec3 *box = (const Vec3 *)corners;
    const Vec3 *faceNormals = (const Vec3 *)normals;
    f32 tmp[3];
    f32 bestDist;
    f32 invLen;
    f32 dist;
    u32 face;
    u32 e;

    if (Lib_BoxContainsPoint(center, corners, normals) != 0u) {
        /* Inside the box: the face with the least depth is the one to push out through. */
        f32 bestDepth = 0.0f;
        const Vec3 *bestNormal = faceNormals;

        for (face = 0u; face < LIB_BOX_FACES; face++) {
            f32 planeDot = Vec3_Dot(&box[planeCorner[face]], &faceNormals[face]);
            f32 centerDot = Vec3_Dot((const Vec3 *)center, &faceNormals[face]);
            f32 depth = planeDot - centerDot;

            if (face == 0u || bestDepth > depth) {
                bestDepth = depth;
                bestNormal = &faceNormals[face];
            }
        }
        /* out may overlap the normals: read the point's inputs before writing it. */
        f32 pointX = sh4_fmac(bestDepth, bestNormal->x, center[0]);
        f32 pointY = sh4_fmac(bestDepth, bestNormal->y, center[1]);
        f32 pointZ = sh4_fmac(bestDepth, bestNormal->z, center[2]);
        f32 normalX;
        f32 normalY;
        f32 normalZ;

        out->point[0] = pointX;
        out->point[1] = pointY;
        out->point[2] = pointZ;

        /* The normal is read in full before it is written, as it may share memory with out. */
        normalX = bestNormal->x;
        normalY = bestNormal->y;
        normalZ = bestNormal->z;
        out->normal[2] = -normalZ;
        out->normal[1] = -normalY;
        out->normal[0] = -normalX;
        out->depth = radius + bestDepth;
        return;
    }

    /* Outside: the first face whose quad contains the centre (behind its plane) gives the contact. */
    for (face = 0u; face < LIB_BOX_FACES; face++) {
        f32 depth;

        if (Lib_QuadPrismContainsPoint(center,
                &box[quad[face][0]].x, &box[quad[face][1]].x,
                &box[quad[face][2]].x, &box[quad[face][3]].x,
                &faceNormals[face].x) == 0u) {
            continue;
        }
        /* The normal points from the face into the box. Faces 4 and 5 negate through Lib_Vec3Negate. */
        if (face < 4u) {
            out->normal[0] = -faceNormals[face].x;
            out->normal[1] = -faceNormals[face].y;
            out->normal[2] = -faceNormals[face].z;
        } else {
            Lib_Vec3Negate(out->normal, &faceNormals[face].x);
        }
        depth = HitDepth(center, &box[planeCorner[face]].x, out->normal);
        SetFaceContact(out, center, radius, depth);
        return;
    }

    /* No face holds the centre: the nearest point on the box edges gives the contact. The first edge writes
     * straight to out; later ones go through tmp and replace out when nearer. */
    Lib_ClosestPointOnSegment(out->point, center, &box[edge[0][0]].x, &box[edge[0][1]].x);
    bestDist = Vec3_DistanceSq((const Vec3 *)out->point, (const Vec3 *)center);
    for (e = 1u; e < LIB_BOX_EDGES; e++) {
        f32 edgeDist;

        Lib_ClosestPointOnSegment(tmp, center, &box[edge[e][0]].x, &box[edge[e][1]].x);
        edgeDist = Vec3_DistanceSq((const Vec3 *)tmp, (const Vec3 *)center);
        if (bestDist > edgeDist) {
            bestDist = edgeDist;
            CopyVec3Bits(out->point, tmp);
        }
    }

    /* Unit direction from the centre to the nearest point, and the distance to it. */
    invLen = sh4_fsrra(bestDist);
    dist = bestDist * invLen;
    Lib_Vec3Sub(out->normal, out->point, center);
    Lib_Vec3Scale(out->normal, out->normal, invLen);
    Lib_Vec3AddScaled(out->point, center, out->normal, (radius + dist) * 0.5f);
    out->depth = radius - dist;
}
