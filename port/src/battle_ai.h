/* Toy Commander's battle mode: computer opponents (battle_ai.c). */
#ifndef BATTLE_AI_H
#define BATTLE_AI_H

#include "game.h"

int BattleAi_Count(void);              /* computer opponents asked for (--battle-bots N, 0..4); 0 = off */
void BattleAi_StepPhysics(f32 step);   /* wraps World_StepPhysics (8c03767e): the bots drive, then the game steps */

#endif
