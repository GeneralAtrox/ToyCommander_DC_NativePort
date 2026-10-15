#include "game.h"

/* Mesh id for a weapon level (1..3), or 0 when the weapon has no mesh table or the level is out of range. */
s32 WeaponDef_GetMeshId(const WeaponDef *def, s32 level)
{
    const s32 *meshes;

    if (def == NULL) {
        return 0;
    }
    if (level < 1 || level > 3) {
        return 0;
    }
    if ((def->flags & WEAPON_DEF_MESH) == 0) {
        return 0;
    }
    meshes = def->mesh;
    return meshes[level - 1];
}
