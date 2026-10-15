#include "game.h"

/* Binds the three menu bodies from their entity ids (stopping at the first failure), then loads the two menu
 * animations. */
void Menu_BindBodies(s32 id0, s32 id1, s32 id2, s32 anim_a, s32 anim_b)
{
    if (MenuObj_Bind(id0, &g_menuBodies[0]) == 0) {
        return;
    }
    if (MenuObj_Bind(id1, &g_menuBodies[1]) == 0) {
        return;
    }
    if (MenuObj_Bind(id2, &g_menuBodies[2]) == 0) {
        return;
    }

    g_menuAnimA = World_GetAnim(anim_a);
    g_menuAnimB = World_GetAnim(anim_b);
}
