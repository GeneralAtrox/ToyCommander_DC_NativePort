/* The demo discs' bonus levels (bonus_levels.c): the calls from the port's other wrappers. */
#ifndef BONUS_LEVELS_H
#define BONUS_LEVELS_H

int BonusLevels_Count(void);   /* bonus levels in the loose folder (0: none, and nothing here changes anything) */
int BonusLevels_On(void);      /* the Kitchen's level select shows the bonus set */
int BonusLevels_Running(void); /* a bonus level is the chosen scene: its result leaves records as they were */
const char *BonusLevels_RunningFile(void);  /* the chosen bonus level's file (NOEL2, ...), NULL for none */
const char *BonusLevels_EntryFile(int number); /* the file of the bonus set's entry 1..3 while it shows, else NULL */
void BonusLevels_MenuInput(void);             /* each menu input (Menu_HandleInput's wrapper): Y switches the set */
int BonusLevels_DrawPrompt(int level_select); /* after the menu's draw: the Y prompt; 1 when it drew the Y coin */
void BonusLevels_Select(s32 *group, s32 *number); /* before Scene_Select: a bonus entry becomes its level's slot */
void BonusLevels_Selected(void);                  /* after Scene_Select: g_scenePath names the bonus file */
int Coop_DrawYCoin(s32 x, s32 y);                 /* coop.c: the Y coin; 0 if it could not be drawn */

#endif
