#include "game.h"

/* Corner i of a box (f32[8][3]). */
static const f32 *Box_Corner(const f32 *corners, u32 index)
{
    return corners + 3u * index;
}

/* 1 when the capsule segment capA-capB touches the box edge from corner i0 to corner i1. */
static u32 Capsule_TouchesEdge(const f32 *corners, u32 i0, u32 i1, const f32 *capA, const f32 *capB, f32 radiusA, f32 radiusB)
{
    return Lib_SegmentHitsTaperedCapsule(Box_Corner(corners, i0), Box_Corner(corners, i1), capA, capB, radiusA, radiusB);
}

/* 1 when the capsule touches box face `face` (quad corners q0..q3): it crosses the face's plane inside the
 * quad, or its cylinder reaches the quad from either end. */
static u32 Capsule_TouchesFace(const f32 *capA, const f32 *capB, f32 radiusA, f32 radiusB, const f32 *corners,
                               const f32 *normals, u32 face, u32 q0, u32 q1, u32 q2, u32 q3)
{
    const f32 *normal = normals + 3u * face;

    if (Lib_SegmentHitsBoxFace(capA, capB, corners, normals, face) != 0u) {
        return 1u;
    }
    if (Lib_CylinderCrossesQuad(Box_Corner(corners, q0), Box_Corner(corners, q1), Box_Corner(corners, q2),
                                Box_Corner(corners, q3), normal, capA, capB, radiusA) != 0u) {
        return 1u;
    }
    return Lib_CylinderCrossesQuad(Box_Corner(corners, q0), Box_Corner(corners, q1), Box_Corner(corners, q2),
                                   Box_Corner(corners, q3), normal, capB, capA, radiusB);
}

/* Contact of the tapered capsule capA-capB with the box: finds the faces the capsule touches and writes the
 * deepest contact to out. Returns 1 when the capsule touches the box. */
u32 Lib_CapsuleBoxContact(LibContact *out, const f32 *corners, const f32 *normals, const f32 *capA, const f32 *capB, f32 radiusA, f32 radiusB)
{
    u32 touchedFaces = 0u;
    u32 face;

    /* A capsule end inside the box touches every face. The test is made twice, as the original does. */
    if (Lib_BoxContainsPoint(capA, corners, normals) != 0u) {
        touchedFaces = LIB_BOX_ALL_FACES;
    } else if (Lib_BoxContainsPoint(capA, corners, normals) != 0u) {
        touchedFaces = LIB_BOX_ALL_FACES;
    }

    if (touchedFaces == 0u) {
        /* The 12 box edges: each touching edge sets the bits of its two faces. */
        if (Capsule_TouchesEdge(corners, 0u, 1u, capA, capB, radiusA, radiusB) != 0u) touchedFaces |= 0x3u;
        if (Capsule_TouchesEdge(corners, 1u, 2u, capA, capB, radiusA, radiusB) != 0u) touchedFaces |= 0x11u;
        if (Capsule_TouchesEdge(corners, 2u, 3u, capA, capB, radiusA, radiusB) != 0u) touchedFaces |= 0x9u;
        if (Capsule_TouchesEdge(corners, 3u, 0u, capA, capB, radiusA, radiusB) != 0u) touchedFaces |= 0x5u;
        if (Capsule_TouchesEdge(corners, 4u, 5u, capA, capB, radiusA, radiusB) != 0u) touchedFaces |= 0x22u;
        if (Capsule_TouchesEdge(corners, 5u, 6u, capA, capB, radiusA, radiusB) != 0u) touchedFaces |= 0x30u;
        if (Capsule_TouchesEdge(corners, 6u, 7u, capA, capB, radiusA, radiusB) != 0u) touchedFaces |= 0x28u;
        if (Capsule_TouchesEdge(corners, 7u, 4u, capA, capB, radiusA, radiusB) != 0u) touchedFaces |= 0x24u;
        if (Capsule_TouchesEdge(corners, 0u, 4u, capA, capB, radiusA, radiusB) != 0u) touchedFaces |= 0x6u;
        if (Capsule_TouchesEdge(corners, 1u, 5u, capA, capB, radiusA, radiusB) != 0u) touchedFaces |= 0x12u;
        if (Capsule_TouchesEdge(corners, 2u, 6u, capA, capB, radiusA, radiusB) != 0u) touchedFaces |= 0x18u;
        if (Capsule_TouchesEdge(corners, 3u, 7u, capA, capB, radiusA, radiusB) != 0u) touchedFaces |= 0xcu;

        /* The six faces, each still untouched: its own quad. */
        if ((touchedFaces & 0x1u) == 0u &&
            Capsule_TouchesFace(capA, capB, radiusA, radiusB, corners, normals, 0u, 0u, 1u, 2u, 3u) != 0u) {
            touchedFaces |= 0x1u;
        }
        if ((touchedFaces & 0x2u) == 0u &&
            Capsule_TouchesFace(capA, capB, radiusA, radiusB, corners, normals, 1u, 4u, 5u, 1u, 0u) != 0u) {
            touchedFaces |= 0x2u;
        }
        if ((touchedFaces & 0x4u) == 0u &&
            Capsule_TouchesFace(capA, capB, radiusA, radiusB, corners, normals, 2u, 4u, 0u, 3u, 7u) != 0u) {
            touchedFaces |= 0x4u;
        }
        if ((touchedFaces & 0x8u) == 0u &&
            Capsule_TouchesFace(capA, capB, radiusA, radiusB, corners, normals, 3u, 3u, 2u, 6u, 7u) != 0u) {
            touchedFaces |= 0x8u;
        }
        if ((touchedFaces & 0x10u) == 0u &&
            Capsule_TouchesFace(capA, capB, radiusA, radiusB, corners, normals, 4u, 1u, 5u, 6u, 2u) != 0u) {
            touchedFaces |= 0x10u;
        }
        if ((touchedFaces & 0x20u) == 0u &&
            Capsule_TouchesFace(capA, capB, radiusA, radiusB, corners, normals, 5u, 7u, 6u, 5u, 4u) != 0u) {
            touchedFaces |= 0x20u;
        }
    }

    if (touchedFaces == 0u) {
        return 0u;
    }

    /* Start from the smallest depth; each touched face may replace it. */
    out->depth = -g_floatMax;
    for (face = 0u; face < LIB_BOX_FACES; face++) {
        if ((touchedFaces & (1u << face)) != 0u) {
            Lib_TaperedCapsuleBoxFaceContact(out, corners, normals, face, capA, capB, radiusA, radiusB);
        }
    }

    /* No face gave a contact: fall back to the capsule axis directions. */
    if (out->depth == -g_floatMax) {
        out->depth = 0.0f;
    } else {
        Lib_CapsuleBoxBestAxis(out, corners, capA, capB, radiusA, radiusB);
    }
    return 1u;
}
