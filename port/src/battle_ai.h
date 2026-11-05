/* Toy Commander's battle mode: computer opponents (battle_ai.c). */
#ifndef BATTLE_AI_H
#define BATTLE_AI_H

#include "game.h"

int BattleAi_Count(void);              /* computer opponents: --battle-bots N, else the menu's (game.battle_bots); 0 = off */
void BattleAi_StepPhysics(f32 step);   /* wraps World_StepPhysics (8c03767e): the bots drive, then the game steps */
s32 BattleAi_WaitChoice(u32 flags, s32 count, s32 *cursor); /* wraps Menu_WaitChoice (8c0234da): the fifth row */
void BattleAi_DrawMatchSetup(void);          /* wraps Menu_DrawMatchSetup (8c02d368): draws it */

#endif
