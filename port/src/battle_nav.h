/* Toy Commander's battle arenas: route maps for computer opponents (battle_nav.c). */
#ifndef BATTLE_NAV_H
#define BATTLE_NAV_H

enum { NAV_GROUND, NAV_AIR, NAV_LAYERS }; /* ground: kind-10 cars and tanks; air: kind-11 planes, kind-12 helicopters */

void BattleNav_ScriptsStartAll(void); /* wraps Scripts_StartAll (8c0431de): in a battle arena, builds the maps */
void BattleNav_Request(void);         /* a bot option: build the maps of every arena from now on */
int BattleNav_Ready(void);            /* 1 once this arena's maps are built */

/* A route from one point to another on a layer, string-pulled: the points to steer through, the last one `to`.
 * Returns how many were written to out (at most max), or -1 when there is none. */
int BattleNav_FindPath(int layer, const float from[3], const float to[3], float (*out)[3], int max);

#endif
