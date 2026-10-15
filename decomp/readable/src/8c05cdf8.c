#include "game.h"

/* Lights the mesh's vertices: walks its groups, and for each one sets the polygon callback that lights its
 * vertices (untextured, textured, or textured with the alternate light). Clears MATERIAL_COLOR2 on the current
 * material while walking, then restores the flags. Returns 0 when the mesh has no polygons. */
s32 MeshNode_LightVertices(MeshNode *node)
{
    MeshIter iter = { NULL, 0 };
    SpriteTexture *texture;
    Material *material;
    MeshPolyFn poly_fn;
    u32 flags;
    s32 more;

    Lights_ToViewSpace(node);
    MeshIter_Init(&iter, node->mesh);
    if (iter.polys_left == 0) {
        return 0;
    }

    node->scratch = g_scratchCur;
    do {
        texture = Mesh_BeginGroup(iter.group);

        material = g_curMaterial;
        flags = material->flags;
        material->flags = flags & ~MATERIAL_COLOR2;

        if (texture == NULL) {
            poly_fn = MeshPoly_LightVertices;
        } else if ((flags & MATERIAL_VALUE30) == 0) {
            poly_fn = MeshPoly_LightVerticesTex;
        } else {
            poly_fn = MeshPoly_LightVerticesTex2;
        }

        more = MeshIter_NextGroup(&iter, poly_fn);

        g_curMaterial->flags = flags;
    } while (more != 0);

    return 1;
}
