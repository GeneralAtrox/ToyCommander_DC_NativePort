#include "game.h"

/* Lib_ModVolEnd reports whether another pass is needed; its result is read from the return register. */
static s32 ModVolEndPending(void)
{
    s32 (*endFn)(void) = (s32 (*)(void))Lib_ModVolEnd;

    return endFn();
}

/* Emits the modifier volume of a mesh node, one pass per Lib_ModVolEnd request.
 * Returns 0 when the mesh has no polygons, else 1. */
s32 MeshNode_DrawModVol(MeshNode *node)
{
    MeshIter iter = { 0, 0 };
    s32 pending;

    MeshIter_Init(&iter, node->mesh);
    if (iter.polys_left == 0) {
        return 0;
    }

    do {
        Lib_ModVolBegin();
        MeshIter_NextGroup(&iter, Lib_ModVolEmitPoly);
        pending = ModVolEndPending();
    } while (pending != 0);

    return 1;
}
