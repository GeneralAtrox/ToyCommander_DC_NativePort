#include "game.h"

/* 1 when segment a-b touches the box: an end inside it, or the segment crossing one of its six faces. */
u32 Lib_SegmentHitsBox(const f32 *a, const f32 *b, const f32 *corners, const f32 *normals)
{
    s32 face;

    if (Lib_BoxContainsPoint(a, corners, normals) != 0) {
        return 1;
    }
    if (Lib_BoxContainsPoint(b, corners, normals) != 0) {
        return 1;
    }
    for (face = 0; face < LIB_BOX_FACES; face++) {
        if (Lib_SegmentHitsBoxFace(a, b, corners, normals, face) != 0) {
            return 1;
        }
    }
    return 0;
}
