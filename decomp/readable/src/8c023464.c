#include "game.h"

/* Sets up menu item `index`: its text, its bound body, its animation (none for anim_id <= 0) and its angle. */
void Menu_SetItem(s32 index, s32 text_id, s32 entity_id, s32 anim_id)
{
    MenuItem *item;

    if (index >= MENU_ITEM_COUNT || index < 0) {
        return;
    }

    item = &g_menuItems[index];
    item->text_id = text_id;
    MenuObj_Bind(entity_id, &item->body);

    if (anim_id > 0) {
        item->anim = World_GetAnim(anim_id);
    } else {
        item->anim = NULL;
    }

    item->angle = g_menuItemAngles[index];
}
