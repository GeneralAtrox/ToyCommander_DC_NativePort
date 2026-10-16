#include "game.h"

/* Emits the clipped pieces of the textured strip's last three vertices, chosen by which of them are behind the
 * near plane, then returns last (1 for the PREV|NEWEST case). */
s32 Lib_ClipStripTexFlush(u32 behindMask, s32 last, f32 alpha)
{
    const LibClipTexStrip *strip = &g_clipTexStrip;
    const LibClipPos *oldestPos = strip->pos[0];
    const LibClipPos *prevPos = strip->pos[1];
    const LibClipPos *newestPos = strip->pos[2];
    const LibClipTexAttr *oldestAttr = strip->attrs[0];
    const LibClipTexAttr *prevAttr = strip->attrs[1];
    const LibClipTexAttr *newestAttr = strip->attrs[2];

    switch (behindMask) {
    case LIB_CLIP_BEHIND_PREV:
        Lib_VtxEmitTexF(newestPos, newestAttr, alpha);
        Lib_ClipStripTexEmitNear(prevPos, prevAttr, newestPos, newestAttr);
        if (last == 0) {
            Lib_VtxRepeatPrevTex();
        }
        return last;

    case LIB_CLIP_BEHIND_OLDEST | LIB_CLIP_BEHIND_PREV:
        Lib_ClipStripTexEmitNear(oldestPos, oldestAttr, newestPos, newestAttr);
        Lib_ClipStripTexEmitNear(prevPos, prevAttr, newestPos, newestAttr);
        Lib_VtxEmitTexF(newestPos, newestAttr, alpha);
        return last;

    case LIB_CLIP_BEHIND_NEWEST:
        Lib_ClipStripTexEmitNear(newestPos, newestAttr, oldestPos, oldestAttr);
        if (last == 0) {
            Lib_VtxRepeatPrevTex();
        }
        Lib_ClipStripTexEmitNear(newestPos, newestAttr, prevPos, prevAttr);
        return last;

    case LIB_CLIP_BEHIND_OLDEST | LIB_CLIP_BEHIND_NEWEST:
        Lib_ClipStripTexEmitNear(newestPos, newestAttr, prevPos, prevAttr);
        return last;

    case LIB_CLIP_BEHIND_PREV | LIB_CLIP_BEHIND_NEWEST:
        Lib_ClipStripTexEmitNear(newestPos, newestAttr, oldestPos, oldestAttr);
        return 1;

    default:
        Lib_ClipStripTexEmitNear(oldestPos, oldestAttr, newestPos, newestAttr);
        if (last == 0) {
            Lib_VtxRepeatPrevTex();
        }
        Lib_VtxEmitTexF(newestPos, newestAttr, alpha);
        return last;
    }
}
