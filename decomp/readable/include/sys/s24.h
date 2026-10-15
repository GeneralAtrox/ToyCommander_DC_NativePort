/* S24: scene selection (the \SCENE\ file path) and CD audio (CDDA) track control. */
#ifndef S24_H
#define S24_H

/* g_gameFlags bits set by Scene_Select */
#define GAME_FLAG_SCENE_SET 0x04u   /* a scene was chosen */
#define GAME_FLAG_SCENE_NONE 0x40u  /* Scene_Select was called with -1 */

/* Scene numbers: group 1..11, number 1..8; table index (group - 1) * 8 + number is 1..88. g_sceneTable has 88
 * entries (TextTable_Load fills 0..87), so index 88 reads the next global, S02's g_textTableLastIndex. */
#define SCENE_TABLE_SIZE 89

/* Globals set by Scene_SetCurrent (names in names/S24.json):
 * g_sceneGroup, g_sceneNumber: the arguments; g_sceneIndex = group * 8 + number - 1;
 * g_sceneIsGroup9: 1 when the table index - 1 is 64..71; g_sceneMarked: 1 for group 8 number 1 and any number 7;
 * g_sceneTable[index]: the scene file path (NULL = no scene); g_scenePath: g_sceneDirPrefix + the file name. */

/* ---- CD audio ---- */

#define CDDA_NO_TRACK (-1)
#define CDDA_SEQUENCE_STEP 0x100   /* added to CddaState.sequence per request */
#define CDDA_SDK_BUSY (-13)        /* SDK result: drive busy, call again */

/* Maps a requested track number to a disc track. */
typedef s32 (*CddaTrackMapFn)(s32 track);

/* A track id (CDDA_NO_TRACK = none) and whether it is paused. */
typedef struct CddaTrack {
    s32 id;                   /* track | sequence number (bits 8 and up) */
    u32 paused;
} CddaTrack;

typedef struct CddaState {
    CddaTrackMapFn map_track; /* 0x00: NULL = none */
    u32 enabled;              /* 0x04: set by Cdda_Init */
    s32 track_base;           /* 0x08: added to every requested track */
    s32 track_count;          /* 0x0c: audio tracks found by Cdda_ScanTracks */
    s32 sequence;             /* 0x10 */
    CddaTrack current;        /* 0x14: what the drive plays */
    CddaTrack request;        /* 0x1c: what the game asked for; Cdda_Update makes current follow it */
} CddaState;

#endif
