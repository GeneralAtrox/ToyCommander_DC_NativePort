#include "game.h"

/* Resolves the material and texture ids of every mesh group into pointers, in place. A texture that fails to
 * resolve (0) is reported to on_error with g_fileError; the REF_ID_NONE ids are passed through unchanged. */
void Mesh_ResolveRefs(Mesh *mesh, RefResolveFn tex_fn, void *tex_arg, RefResolveFn mat_fn, void *mat_arg, RefErrorFn on_error)
{
    LibMeshPartIter iter;
    void *group;

    group = Lib_MeshPartIterBegin(&iter, mesh);
    while (group != 0) {
        /* MeshGroup words not declared in context: material id at 0, texture id at 4. */
        u32 *material_ref = (u32 *)group;
        u32 *texture_ref = material_ref + 1;
        u32 texture_id;
        u32 resolved;

        *material_ref = mat_fn(*material_ref, mat_arg);

        texture_id = *texture_ref;
        if (texture_id == REF_ID_NONE || texture_id == REF_ID_NONE_2) {
            *texture_ref = tex_fn(texture_id, tex_arg);
        } else {
            g_fileError = FILE_ERR_NONE;
            resolved = tex_fn(texture_id, tex_arg);
            *texture_ref = resolved;
            if (resolved == 0 && on_error != 0) {
                on_error(g_fileError, group);
            }
        }

        group = Lib_MeshPartIterNext(&iter);
    }
}
