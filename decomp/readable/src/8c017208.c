#include "game.h"

/* Clears the projectile's animated parts and sets each one's scale to 1.0. */
void ProjectileNodeAnims_Init(ProjectileNodeAnim *anims)
{
    s32 i;

    Mem_Zero(anims, sizeof(ProjectileNodeAnim));
    Mem_Zero(&anims[1], 2 * sizeof(ProjectileNodeAnim));
    for (i = 0; i < PROJECTILE_NODE_ANIMS; i++) {
        anims[i].scale = 1.0f;
    }
}
