#include "game.h"

/* Installs the UV animation functions into slots 1..3 of the mesh colour function table. */
void Mesh_InstallUvFns(void)
{
    u32 *fns = (u32 *)(uintptr_t)g_meshColorFns;

    fns[1] = (u32)(uintptr_t)Tread_OffsetUvLeft;
    fns[2] = (u32)(uintptr_t)Tread_OffsetUvRight;
    fns[3] = (u32)(uintptr_t)Mesh_UvAtlasAnim;
}
