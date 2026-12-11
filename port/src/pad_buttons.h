/* Toy Commander's extra controller buttons (pad_buttons.c). */
#ifndef PAD_BUTTONS_H
#define PAD_BUTTONS_H
u32 PadButtons_InputMapUpdate(InputMap *map);              /* wraps InputMap_Update (8c066598) */
u32 PadButtons_BossCombo(void);             /* Boss streak's buttons (HOST_PAD_* bits, all held together) */
const char *PadButtons_BossComboName(void); /* and their name for the HUD: "L3+R3" ... */
#endif
