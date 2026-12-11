/* Toy Commander: fixes for the original game's own bugs that the user chose (game_fixes.c). Always on. */
#ifndef GAME_FIXES_H
#define GAME_FIXES_H

#include "game.h"

s32 GameFix_ProjectileZones(Projectile *p); /* wraps Projectile_UpdateZones (8c045faa): the projectile teleport */
s32 GameFix_GridUpdate(GridNode *node);     /* wraps GridNode_Update (8c04472a): repairs the original's copy */
int GameFix_ProjectileTeleports(void);      /* projectile teleports repaired so far (tests and the bots' summary) */

#endif
