/* Toy Commander's menus by the mouse (menu_pointer.c; the kit's menu pointer, contract 2.12.0). */
#ifndef TC_MENU_POINTER_H
#define TC_MENU_POINTER_H
#include "game.h"

void MenuPointer_Frame(void); /* each frame of menu input, before Menu_HandleInput: the entries to the kit */
void MenuPointer_DrawOptionSelector(s32 *value, s32 count, const char **labels, s32 button, f32 x, f32 y, f32 scale);

#endif
