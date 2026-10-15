#include "game.h"

/* Two boxes overlap when an edge of either box reaches into the other box. Each box's 12 edges are tested
 * against the other box, using the other box's corners and normals. */
u32 Lib_BoxOverlapBox(const f32 *cornersA, const f32 *cornersB, const f32 *normalsA, const f32 *normalsB)
{
    /* Stack words of the calls: the two normal sets, then the current edge's far corner (byte offset and index). */
    u32 frame[11];
    u32 edge;
    s32 cornerFrom;
    s32 cornerTo;

    frame[0] = (u32)(uintptr_t)normalsA;
    frame[1] = (u32)(uintptr_t)normalsB;

    for (edge = 0; edge < LIB_BOX_EDGES; edge++) {
        cornerFrom = g_hullEdges[edge][0];
        cornerTo = g_hullEdges[edge][1];
        frame[3] = (u32)cornerTo;
        frame[2] = (u32)(cornerTo * 3 * 4);

        if (Lib_SegmentHitsBox(cornersA + 3 * cornerFrom, cornersA + 3 * cornerTo, cornersB, normalsB)) {
            return 1u;
        }
        if (Lib_SegmentHitsBox(cornersB + 3 * cornerFrom, cornersB + 3 * cornerTo, cornersA, normalsA)) {
            return 1u;
        }
    }
    return 0u;
}
