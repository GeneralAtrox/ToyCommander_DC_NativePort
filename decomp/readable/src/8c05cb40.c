#include "game.h"

/* Releases the cache entry and the texture of every part of a mesh. */
void Mesh_ReleaseTextures(void *mesh)
{
    LibMeshPartIter iter;
    void *part;

    part = Lib_MeshPartIterBegin(&iter, mesh);
    while (part != NULL) {
        Lib_ResCacheRelease(*(u32 *)part);
        Texture_Release((SpriteTexture *)(uintptr_t)*(u32 *)((u8 *)part + 4));
        part = Lib_MeshPartIterNext(&iter);
    }
}
