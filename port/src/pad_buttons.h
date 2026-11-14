/* Toy Commander's extra controller buttons (pad_buttons.c). */
#ifndef PAD_BUTTONS_H
#define PAD_BUTTONS_H
#define PAD_BUTTONS_MENU_ITEMS 12u
u32 PadButtons_InputMapUpdate(InputMap *map);              /* wraps InputMap_Update (8c066598) */
unsigned PadButtons_Menu(PortMenuItem *out, unsigned cap); /* the Input menu's entries, for game_menu_extra */
u32 PadButtons_BossCombo(void);             /* Boss streak's buttons (HOST_PAD_* bits, all held together) */
const char *PadButtons_BossComboName(void); /* and their name for the HUD: "L3+R3" ... */
#endif
