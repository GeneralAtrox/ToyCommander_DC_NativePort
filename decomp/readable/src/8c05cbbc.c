#include "game.h"

/* Frees a mesh: releases the resource key and texture of each of its parts, then the mesh block. */
void Mesh_Free(void *mesh)
{
    LibMeshPartIter iter;
    void *part;

    part = Lib_MeshPartIterBegin(&iter, mesh);
    while (part != NULL) {
        Lib_ResCacheRelease(*(u32 *)part);
        Texture_Release((SpriteTexture *)(uintptr_t)*(u32 *)((u8 *)part + 4));
        part = Lib_MeshPartIterNext(&iter);
    }
    Mem_FreeAligned(mesh);
}
