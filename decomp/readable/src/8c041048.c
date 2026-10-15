#include "game.h"

/* Resolves a mesh's texture and material ids and reports failures, by handing the mesh to Mesh_ResolveRefs. */
void Ghq_ResolveMesh(Mesh *mesh)
{
    Mesh_ResolveRefs(mesh,
                     (RefResolveFn)Texture_Get, NULL,
                     (RefResolveFn)World_GetMaterial, NULL,
                     (RefErrorFn)Material_AcquireForError);
}
