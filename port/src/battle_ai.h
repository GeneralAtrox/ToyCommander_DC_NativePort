/* Toy Commander's battle mode: computer opponents (battle_ai.c). */
#ifndef BATTLE_AI_H
#define BATTLE_AI_H

#include "game.h"

int BattleAi_Count(void);              /* computer opponents: --battle-bots N, else the menu's (game.battle_bots); 0 = off */
void BattleAi_StepPhysics(f32 step);   /* wraps World_StepPhysics (8c03767e): the bots drive, then the game steps */
s32 BattleAi_WaitChoice(u32 flags, s32 count, s32 *cursor); /* wraps Menu_WaitChoice (8c0234da): the fifth row */
void BattleAi_DrawMatchSetup(void);          /* wraps Menu_DrawMatchSetup (8c02d368): draws it */
/* With a human in every slot the bots get vehicles of their own: copies of the arena's units, added past its own
 * entities by World_SpawnEntities' wrapper (coop.c). CopySources picks their descriptions (0: none), CopiesSpawned
 * readies them; FrontEndCommand wraps FrontEnd_Command (8c0253f8) for the arena scripts a copy runs. */
int BattleAi_CopySources(const GameWorld *w, s32 count, const EntityDesc **out);
void BattleAi_CopiesSpawned(GameWorld *w, s32 first, int n);
s32 BattleAi_FrontEndCommand(s32 cmd);
/* wraps World_InitPoolC (8c0186da): a battle with more than CLASSIC_MAX bots gets a larger gun-tracer pool */
s32 BattleAi_InitPoolC(s32 capacity);

#endif
