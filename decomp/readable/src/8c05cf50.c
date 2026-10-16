#include "game.h"

/* Emits the modifier volume of a mesh node, one pass per Lib_ModVolEnd request.
 * Returns 0 when the mesh has no polygons, else 1. */
s32 MeshNode_DrawModVol(MeshNode *node)
{
    MeshIter iter = { 0, 0 };
    s32 more;

    MeshIter_Init(&iter, node->mesh);
    if (iter.polys_left == 0) {
        return 0;
    }

    do {
        sh4_set_r(14, sh4_r(14));
        Lib_ModVolBegin();
        more = MeshIter_NextGroup(&iter, Lib_ModVolEmitPoly);
        sh4_set_r(14, sh4_r(14));
        Lib_ModVolEnd();
    } while (more != 0);

    return 1;
}
