#include "game.h"

/* Runs Projectile_Collide on each live projectile that is not pending. A collision can free projectiles, so after
 * one the walk restarts from the head of the pool (and stops if the pool is now empty). */
void Projectiles_CheckCollisions(void)
{
    GameWorld *world = g_world;
    Projectile *projectile;

    if (world->mem.pool_a.used == 0) {
        return;
    }
    projectile = (Projectile *)world->mem.pool_a.active;
    while (projectile != NULL) {
        if ((projectile->flags & PROJECTILE_PENDING) == 0) {
            if (Projectile_Collide(projectile) != 0) {
                world = g_world;
                if (world->mem.pool_a.used == 0) {
                    return;
                }
                projectile = (Projectile *)world->mem.pool_a.active;
                continue;
            }
        }
        projectile = projectile->next;
    }
}
