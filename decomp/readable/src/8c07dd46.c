#include "game.h"

/* Sutherland-Hodgman clip of the polygon verts[count] to the side dot(v, normal) <= dot(planePoint, normal).
 * verts[count] is first set to verts[0] (so verts needs count + 1 entries). Kept and crossing vertices go to
 * out; returns how many were written. */
s32 Lib_ClipPolygonToPlane(f32 *verts, f32 *out, s32 count, const f32 *planePoint, const f32 *planeNormal)
{
    Vec3 *inVerts = (Vec3 *)verts;
    Vec3 *outVerts = (Vec3 *)out;
    const Vec3 *plane = (const Vec3 *)planePoint;
    const Vec3 *normal = (const Vec3 *)planeNormal;
    f32 planeDist;
    f32 prevDot;
    f32 nextDot;
    s32 prevInside;
    s32 nextInside;
    Vec3 *prev;
    Vec3 *next;
    s32 outCount = 0;
    s32 i;

    inVerts[count] = inVerts[0];

    planeDist = Vec3_Dot(plane, normal);
    prevDot = Vec3_Dot(&inVerts[0], normal);
    prevInside = !(prevDot > planeDist);

    prev = &inVerts[0];
    for (i = 0; i < count; i++) {
        next = &inVerts[i + 1];
        nextDot = Vec3_Dot(next, normal);
        nextInside = !(nextDot > planeDist);

        if (prevInside) {
            outVerts[outCount] = *prev;
            outCount++;
        }

        if (prevInside != nextInside) {
            Vec3 *hit = &outVerts[outCount];
            f32 dx = next->x - prev->x;
            f32 dy = next->y - prev->y;
            f32 dz = next->z - prev->z;
            f32 t;
            f32 hitX;
            f32 hitY;
            f32 hitZ;

            /* the edge vector is parked in the output slot first; out may overlap verts, and prev is read again */
            hit->x = dx;
            hit->y = dy;
            hit->z = dz;

            t = (prevDot - planeDist) / (prevDot - nextDot);
            hitX = prev->x + t * dx;
            hitY = prev->y + t * dy;
            hitZ = prev->z + t * dz;
            hit->z = hitZ;
            hit->y = hitY;
            hit->x = hitX;
            outCount++;
        }

        prevDot = nextDot;
        prev = next;
        prevInside = nextInside;
    }

    return outCount;
}
