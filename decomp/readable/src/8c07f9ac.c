#include "game.h"

/* Cross product a x b. */
static Vec3 CrossProduct(const Vec3 *a, const Vec3 *b)
{
    Vec3 result;

    result.x = a->y * b->z - a->z * b->y;
    result.y = a->z * b->x - a->x * b->z;
    result.z = a->x * b->y - a->y * b->x;
    return result;
}

static void CopyVec3(f32 *dst, const Vec3 *src)
{
    dst[0] = src->x;
    dst[1] = src->y;
    dst[2] = src->z;
}

/* Smallest gap dot(from, axis) - dot(corner, axis) over the box corners. The deepest corner is written to
 * *deepest only when it improves the gap, so the caller keeps the last one found. */
static f32 DeepestCornerGap(const Vec3 *from, const Vec3 *axis, const Vec3 *corners, Vec3 *deepest)
{
    f32 best = g_floatMax;
    s32 i;

    for (i = 0; i < LIB_BOX_CORNERS; i++) {
        f32 fromDot = Vec3_Dot(from, axis);
        f32 cornerDot = Vec3_Dot(&corners[i], axis);
        f32 gap = fromDot - cornerDot;

        if (best > gap) {
            best = gap;
            *deepest = corners[i];
        }
    }
    return best;
}

/* The 8 corners are scanned only when their 32-bit address range does not wrap (raw.c's loop test). */
static s32 BoxCornersInRange(const Vec3 *corners)
{
    u32 start = (u32)(uintptr_t)corners;
    u32 end = start + LIB_BOX_CORNERS * (u32)sizeof(Vec3);

    return start < end;
}

/* DeepestCornerGap for an axis of the capsule's own search; no corners give g_floatMax (no contact). */
static f32 AxisCornerGap(const Vec3 *from, const Vec3 *axis, const Vec3 *corners, Vec3 *deepest)
{
    if (!BoxCornersInRange(corners)) {
        return g_floatMax;
    }
    return DeepestCornerGap(from, axis, corners, deepest);
}

/* Keeps the candidate axis as the contact when its gap is a penetration (<= 0) deeper than the current one. */
static void RecordContact(LibContact *out, f32 gap, const Vec3 *normal, const Vec3 *point)
{
    if (gap > 0.0f) {
        return;
    }
    if (gap > out->depth) {
        out->depth = gap;
        CopyVec3(out->normal, normal);
        CopyVec3(out->point, point);
    }
}

/* Finds the deepest box corner behind the capsule along the capsule axis (both ways) and around it, at the
 * angles of LIB_AXIS_SEARCH_*, and records the best separating direction in out. */
void Lib_CapsuleBoxBestAxis(LibContact *out, const f32 *corners, const f32 *capA, const f32 *capB, f32 radiusA, f32 radiusB)
{
    const Vec3 *box = (const Vec3 *)corners;
    const Vec3 *centreA = (const Vec3 *)capA;
    const Vec3 *centreB = (const Vec3 *)capB;
    Vec3 axis;
    Vec3 normal;
    Mat3 frame;
    Vec3 deepest = { 0.0f, 0.0f, 0.0f };
    Vec3 dir;
    Vec3 slope;
    Vec3 scaled;
    Vec3 sideAxis;
    Vec3 plus;
    Vec3 minus;
    Vec3 from;
    f32 radiusDelta;
    f32 gap;
    f32 sinAngle;
    f32 cosAngle;
    u32 angle;

    axis.x = centreB->x - centreA->x;
    axis.y = centreB->y - centreA->y;
    axis.z = centreB->z - centreA->z;
    Vec3_Normalize(&normal, &axis);
    Mat3_FromForward(&frame, &axis, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, axis.x, 0.0f, 0.0f);

    /* The capsule axis, both ways. */
    gap = AxisCornerGap(centreA, &normal, box, &deepest);
    RecordContact(out, gap, &normal, &deepest);

    normal.x = -normal.x;
    normal.y = -normal.y;
    normal.z = -normal.z;
    gap = AxisCornerGap(centreB, &normal, box, &deepest);
    RecordContact(out, gap, &normal, &deepest);

    /* Directions around the axis: the tapered side of the capsule at each angle. */
    for (angle = LIB_AXIS_SEARCH_START; angle != 0u; angle -= LIB_AXIS_SEARCH_STEP) {
        sh4_fsca(angle, &sinAngle, &cosAngle);

        dir.x = frame.row[0].x * cosAngle + frame.row[1].x * sinAngle;
        dir.y = frame.row[0].y * cosAngle + frame.row[1].y * sinAngle;
        dir.z = frame.row[0].z * cosAngle + frame.row[1].z * sinAngle;

        radiusDelta = radiusB - radiusA;
        slope.x = dir.x * radiusDelta;
        slope.y = dir.y * radiusDelta;
        slope.z = dir.z * radiusDelta;

        scaled.x = dir.x * radiusA;
        scaled.y = dir.y * radiusA;
        scaled.z = dir.z * radiusA;

        sideAxis = CrossProduct(&axis, &dir);

        plus.x = axis.x + slope.x;
        plus.y = axis.y + slope.y;
        plus.z = axis.z + slope.z;
        normal = CrossProduct(&plus, &sideAxis);
        Vec3_Normalize(&normal, &normal);

        from.x = centreA->x + scaled.x;
        from.y = centreA->y + scaled.y;
        from.z = centreA->z + scaled.z;
        gap = DeepestCornerGap(&from, &normal, box, &deepest);
        RecordContact(out, gap, &normal, &deepest);

        minus.x = axis.x - slope.x;
        minus.y = axis.y - slope.y;
        minus.z = axis.z - slope.z;
        normal = CrossProduct(&sideAxis, &minus);
        Vec3_Normalize(&normal, &normal);

        from.x = centreA->x - scaled.x;
        from.y = centreA->y - scaled.y;
        from.z = centreA->z - scaled.z;
        gap = DeepestCornerGap(&from, &normal, box, &deepest);
        RecordContact(out, gap, &normal, &deepest);
    }
}
