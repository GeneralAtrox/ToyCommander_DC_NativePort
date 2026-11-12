/* Toy Commander's battle vehicle choice (battle_vehicles.c): the 27 choices' classes, the "Vehicle types" option and
 * its filter, and the hints that show how to change vehicle. */
#ifndef BATTLE_VEHICLES_H
#define BATTLE_VEHICLES_H

#include "game.h"

#define BV_ROWS 3 /* the respawn card's rows, in the order drawn: planes, helicopters, ground */

int BattleVehicles_Hints(void);           /* 0: --battle-vehicle-hints 0, the added select and card text not drawn */
int BattleVehicles_Types(void);           /* 0 all, 1 planes (and helicopters), 2 ground: --battle-vehicle-types, else
                                           * the menu's (game.battle_vehicle_types) */
int BattleVehicles_KindOf(s32 choice);    /* 10 ground, 11 plane, 12 helicopter (choices 18..23, 0..17, 24..26) */
int BattleVehicles_RowOf(s32 choice);     /* 0 planes, 1 helicopters, 2 ground */
s32 BattleVehicles_RowFirst(int row);
int BattleVehicles_RowCount(int row);
const char *BattleVehicles_RowName(int row); /* in the game's language */
int BattleVehicles_KindAllowed(int kind);
int BattleVehicles_Allowed(s32 choice);
int BattleVehicles_CardPos(s32 choice);   /* place in the card's order (the rows one after another), 0..26 */
s32 BattleVehicles_CardAt(int pos);
s32 BattleVehicles_CardStep(s32 choice, int dir); /* the next allowed choice that way in the card's order */
s32 BattleVehicles_RowStart(int row);     /* the row's first allowed choice, -1 for none */
void BattleVehicles_Snap(int slot, const char *where); /* a disallowed choice becomes the first allowed (logged) */
int BattleVehicles_BotWant(int i);        /* the kind bot i looks for first */
void BattleVehicles_BotPicked(int bot, int kind, int fallback);
int BattleVehicles_BossCopyOk(int bot, int kind); /* a bot may take the boss copy of this kind (logged when not) */

/* The menus and the arena (called from coop.c's and battle_ai.c's wrappers; nothing new is wrapped). */
void BattleVehicles_SelectBefore(void);   /* around Menu_HandleInput on the player select screen */
void BattleVehicles_SelectAfter(void);
void BattleVehicles_DrawSelect(void);     /* after Menu_DrawFrontEnd while the player select screen shows */
void BattleVehicles_DrawCard(s32 player); /* the game's respawn card (boss streaks off) */
const char *BattleVehicles_UpDownHint(void); /* "Up/Down: type", for the streaks' card */
s32 BattleVehicles_SlotCommand(s32 cmd);  /* FrontEnd_Command 0..3: a slot's choice for the arena script */
void BattleVehicles_ArenaStart(void);
void BattleVehicles_Tick(void);           /* each game tick in a battle: the spawned vehicles' kinds (log) */
const char *BattleVehicles_MenuLabel(void);
/* The option's selector on the match setup screen (its right edge at x), the choice saved at once. */
void BattleVehicles_MenuRow(s32 button, f32 x, f32 y);

#endif
