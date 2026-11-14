/* Toy Commander: multiplayer balance (mp_balance.c) and the music option's non-stop choices (music_modes.c). */
#ifndef MP_BALANCE_H
#define MP_BALANCE_H

#include "game.h"

int MpBalance_Here(void);          /* a battle arena is running (the balance applies only there) */
int MpBalance_StreakAt(int rung);  /* Boss streak: kills for rung 0..7 (the table's first + rung * step) */
void MpBalance_ArenaStart(void);   /* battle_ai.c's BattleAi_ArenaStart: a new arena */
void MpBalance_Tick(void);         /* battle_ai.c's BattleAi_StepPhysics, before the game's physics: the common health */
/* game.json wraps */
s32 MpBalance_ProjectileSpawn(Entity *owner, s32 point, const WeaponSlot *slot, Entity *target, s32 play_sound); /* 8c016980 */
s32 MpBalance_PlaceMine(Entity *owner, Projectile *p);       /* 8c016c1c */
void MpBalance_ProjectilesUpdate(void);                      /* 8c017382 */
s32 MpBalance_PickupApply(s32 type, s32 amount, Entity *unit); /* 8c010cd0 */

/* music_modes.c: FrontEndCommand answers commands 0x0e and 0x75 for the two new choices (*handled 1), else leaves them */
s32 MusicModes_FrontEndCommand(s32 cmd, int *handled);
void MusicModes_CddaUpdate(void);       /* wraps Cdda_Update (8c049b44): a track that ended starts the next */
void MusicModes_Play(s32 track);        /* wraps Music_Play (8c0230ae): which track the game asked for */
void MusicModes_DrawSoundOptions(void); /* wraps Menu_DrawSoundOptions (8c02c998): the selector with 14 choices */
void MusicModes_ClampLoaded(void);       /* after Save_LoadSettings: a choice past 13 reads as 0 */

#endif
