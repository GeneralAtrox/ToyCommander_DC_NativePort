#include "game.h"

/* |x|: clears the sign bit only. */
static f32 lib_abs(f32 x)
{
    union {
        f32 f;
        u32 u;
    } v;

    v.f = x;
    v.u &= 0x7fffffffu;
    return v.f;
}

/* Vertex or normal `index` of a packed array of 3-float vectors. */
static const Vec3 *lib_vec_at(const f32 *base, s32 index)
{
    return (const Vec3 *)(base + 3 * index);
}

/* Clips the quad in polygon to the four side planes of face `face` of a box (corner points and neighbouring
 * face normals), ping-ponging between polygon and scratch. Returns the number of vertices left; they are in
 * polygon. */
static s32 lib_clip_to_face_sides(Vec3 *polygon, Vec3 *scratch, const f32 *corners, const f32 *normals, s32 face)
{
    const s8 *faceCorners = g_hullFaceCorners[face];
    const s8 *neighbours = g_hullFaceNeighbors[face];
    s32 count = 4;
    s32 side;

    for (side = 0; side < 4 && count != 0; side++) {
        const f32 *planePoint = (const f32 *)lib_vec_at(corners, faceCorners[side]);
        const f32 *planeNormal = (const f32 *)lib_vec_at(normals, neighbours[side]);

        if (side % 2 == 0) {
            count = Lib_ClipPolygonToPlane((f32 *)polygon, (f32 *)scratch, count, planePoint, planeNormal);
        } else {
            count = Lib_ClipPolygonToPlane((f32 *)scratch, (f32 *)polygon, count, planePoint, planeNormal);
        }
    }
    return count;
}

/* out->point = sum / count. */
static void lib_store_mean_point(LibContact *out, const Vec3 *sum, s32 count)
{
    f32 inv = 1.0f / (f32)count;

    out->point[0] = sum->x * inv;
    out->point[1] = sum->y * inv;
    out->point[2] = sum->z * inv;
}

/* Face `face` of box A as the separating plane: the deepest vertex of the faces of box B clipped to its sides. */
static void lib_contact_on_face_a(LibContact *out, const f32 *cornersA, const f32 *cornersB, const f32 *normalsA,
                                  s32 face, Vec3 *polygon, Vec3 *scratch)
{
    const Vec3 *normal = lib_vec_at(normalsA, face);
    f32 planeDot = Vec3_Dot(lib_vec_at(cornersA, g_hullFaceCorners[face][0]), normal);
    f32 best = -g_floatMax;
    Vec3 sum = { 0.0f, 0.0f, 0.0f };
    s32 hits = 0;
    s32 faceB;

    for (faceB = 0; faceB < 6; faceB++) {
        s32 count;
        s32 k;

        for (k = 0; k < 4; k++) {
            polygon[k] = *lib_vec_at(cornersB, g_hullFaceCorners[faceB][k]);
        }
        count = lib_clip_to_face_sides(polygon, scratch, cornersA, normalsA, face);
        for (k = 0; k < count; k++) {
            f32 d = planeDot - Vec3_Dot(&polygon[k], normal);
            f32 tolerance = best * 0.099999994f;

            if (tolerance > lib_abs(d - best)) {
                if (d > best) {
                    best = d;
                }
                sum.x = sum.x + polygon[k].x;
                sum.y = sum.y + polygon[k].y;
                sum.z = sum.z + polygon[k].z;
                hits = hits + 1;
            } else if (d > best) {
                best = d;
                hits = 1;
                sum = polygon[k];
            }
        }
    }

    if (best > -0.0001f && best < 0.0f) {
        best = 0.0f;
    }
    if (!(best < 0.0f) && -out->depth > best) {
        lib_store_mean_point(out, &sum, hits);
        out->depth = -best;
        out->normal[0] = normal->x;
        out->normal[1] = normal->y;
        out->normal[2] = normal->z;
    }
}

/* Face `face` of box B as the separating plane: as lib_contact_on_face_a with the boxes swapped, the normal flipped. */
static void lib_contact_on_face_b(LibContact *out, const f32 *cornersA, const f32 *cornersB, const f32 *normalsB,
                                  s32 face, Vec3 *polygon, Vec3 *scratch)
{
    const Vec3 *normal = lib_vec_at(normalsB, face);
    f32 planeDot = Vec3_Dot(lib_vec_at(cornersB, g_hullFaceCorners[face][0]), normal);
    f32 best = -g_floatMax;
    Vec3 sum = { 0.0f, 0.0f, 0.0f };
    s32 hits = 0;
    s32 faceA;

    for (faceA = 0; faceA < 6; faceA++) {
        s32 count;
        s32 k;

        for (k = 0; k < 4; k++) {
            polygon[k] = *lib_vec_at(cornersA, g_hullFaceCorners[faceA][k]);
        }
        count = lib_clip_to_face_sides(polygon, scratch, cornersB, normalsB, face);
        for (k = 0; k < count; k++) {
            f32 d = planeDot - Vec3_Dot(&polygon[k], normal);

            if (1.0f > lib_abs(d - best)) {
                if (d > best) {
                    best = d;
                }
                sum.x = sum.x + polygon[k].x;
                sum.y = sum.y + polygon[k].y;
                sum.z = sum.z + polygon[k].z;
                hits = hits + 1;
            } else if (d > best) {
                best = d;
                hits = 1;
                sum = polygon[k];
            }
        }
    }

    if (best > -1.0f && best < 0.0f) {
        best = 0.0f;
    }
    if (!(best < 0.0f) && -out->depth > best) {
        lib_store_mean_point(out, &sum, hits);
        out->depth = -best;
        out->normal[0] = -normal->x;
        out->normal[1] = -normal->y;
        out->normal[2] = -normal->z;
    }
}

/* Contact of two boxes: the deepest face contact over the faces of both boxes. out->depth is negative for a
 * penetration; it starts at -g_floatMax. */
void Lib_BoxBoxContact(LibContact *out, const f32 *cornersA, const f32 *cornersB, const f32 *normalsA, const f32 *normalsB)
{
    Vec3 polygon[8];
    Vec3 scratch[8];
    s32 face;

    out->depth = -g_floatMax;
    for (face = 0; face < 6; face++) {
        lib_contact_on_face_a(out, cornersA, cornersB, normalsA, face, polygon, scratch);
    }
    for (face = 0; face < 6; face++) {
        lib_contact_on_face_b(out, cornersA, cornersB, normalsB, face, polygon, scratch);
    }
}
