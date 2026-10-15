#include "game.h"

/* Frees the oldest mine in the projectile pool: the live mine with the lowest spawn sequence number. Its expire
 * effect plays first. Does nothing when there is no mine. */
void Projectiles_FreeOldestMine(void)
{
    GameWorld *world = g_world;
    Projectile *p;
    Projectile *oldest = NULL;
    u32 oldest_seq = 0xffffffffu;

    p = (Projectile *)world->mem.pool_a.active;
    while (p != NULL) {
        if ((p->flags & PROJECTILE_MINE) != 0u && p->seq <= oldest_seq) {
            oldest_seq = p->seq;
            oldest = p;
        }
        p = p->next;
    }

    if (oldest != NULL) {
        Projectile_PlayExpireFx(oldest);
        Projectile_Free(oldest);
    }
}
