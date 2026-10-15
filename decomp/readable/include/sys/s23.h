/* S23: sound playback (AICA channels, sample and sound caches, sound voices with distance, pan and Doppler),
 * the scene frame update, pause and scene-end requests, and the script ops that drive them.
 * SoundDef, SoundPart, SoundVoice, SoundPosFn and g_soundVoices are S10's (s10_fx.h, after this header): this
 * header uses them by struct tag and gives accessor macros for the fields S10 has not declared yet
 * (requests/S23.md). LibSoundSample and LibCache are in sdk_lib.h. */
#ifndef S23_H
#define S23_H

struct SoundDef;

/* ---- AICA channels ----
 * g_soundChannels holds the wanted state of each of the 64 AICA ports; S22's 8c04a268 (called by SoundChan_Update)
 * compares it with the state it last sent and calls the acDigi* functions for every difference. A channel is
 * taken while g_soundChanBusy[chan] is nonzero; the driver clears it when the port is closed and data is NULL.
 * A channel handle is (sequence << 8) | channel; g_soundChanHandles[chan] holds the live handle of each
 * channel, SOUND_HANDLE_NONE when none. */
#define SOUND_CHANNEL_COUNT 64
#define SOUND_HANDLE_NONE 0xffffffffu
#define SOUND_HANDLE_CHANNEL(h) ((h) & 0xffu)  /* the channel of a handle */
#define SOUND_HANDLE_SEQ_STEP 0x100u           /* g_soundChanHandleSeq step per opened channel */
#define SOUND_CHAN_LINKED 0x100u               /* SoundChannel.link: | the partner channel (played together) */

#define SOUND_VOLUME_MAX 127   /* volume and pan arguments are clamped to 0..127 */
#define SOUND_PAN_CENTER 64    /* SoundVoice_ComputePan: straight ahead or unplaced */
#define SOUND_CHAN_PAN_MONO 15 /* SoundChannel.pan in mono (g_soundMono) */

typedef struct SoundChannel {
    u32 serial;              /* 0x00: g_soundChanSerial when set up; a new value restarts the port */
    const void *data;        /* 0x04: sample data (LibSoundSample.data); NULL = release the channel */
    u32 size;                /* 0x08: data bytes */
    s32 format;              /* 0x0c: LibSoundSample.format */
    u32 base_rate;           /* 0x10: sample rate at pitch 0 */
    u32 rate;                /* 0x14: rate sent: base_rate * 2^(pitch / 12) (the driver computes it) */
    f32 pitch;               /* 0x18: semitones */
    u16 link;                /* 0x1c: SOUND_CHAN_LINKED | partner channel; 0 = none */
    s8 volume;               /* 0x1e: 0..15 (volume 0..127 >> 3) */
    s8 pan;                  /* 0x1f: 0..31 sent; SOUND_CHAN_PAN_MONO in mono */
    u8 pan_wanted;           /* 0x20: 0..31 (pan 0..127 >> 2); copied to pan unless mono */
    u8 oneshot;              /* 0x21: 1 = play once; 0 = loop. Only one-shot channels are taken over */
    u8 open;                 /* 0x22: 1 = the port should be open (set up) */
    u8 play;                 /* 0x23: 1 = the port should play */
} SoundChannel; /* 0x24 bytes */

/* ---- Sound descriptions (S10's SoundDef / SoundPart) ----
 * A SoundDef has count parts of 0x8c bytes. A part plays one sample; its envelope (SOUND_PART_ENVELOPE: point_count
 * points, else only points[0]) maps the voice's intensity to a volume (0..127, scaled by the part's volume when
 * loaded) and a pitch offset (semitones, added to the part's pitch). */
#define SOUND_PART_ENVELOPE 0x01u   /* SoundPart.flags: use point_count envelope points */
#define SOUND_PART_POINTS_MAX 8

typedef struct SoundEnvPoint {
    f32 x;                   /* intensity at this point (ascending) */
    f32 volume;              /* multiplied by the part's volume when the sound is loaded */
    f32 pitch;               /* semitones, added to the part's pitch */
} SoundEnvPoint; /* 0xc bytes */

/* SoundPart fields S10 has not declared (p: a SoundPart pointer). */
#define SOUND_PART_ONESHOT(p) (((const u8 *)(p))[0x02])      /* 1 = play once; 0 = loop (S10's unknown_02) */
#define SOUND_PART_POINT_COUNT(p) (((const u8 *)(p))[0x03])  /* envelope points (with SOUND_PART_ENVELOPE) */
#define SOUND_PART_SAMPLE(p) (*(LibSoundSample **)((u8 *)(p) + 0x04)) /* an index or id until resolved */
#define SOUND_PART_PITCH(p) (*(f32 *)((u8 *)(p) + 0x08))      /* semitones; SoundPart_RandomizePitch sets it */
#define SOUND_PART_PITCH_MIN(p) (*(f32 *)((u8 *)(p) + 0x18))
#define SOUND_PART_PITCH_RANGE(p) (*(f32 *)((u8 *)(p) + 0x1c)) /* pitch = min + rand() / 32767 * range */
#define SOUND_PART_VOLUME(p) (*(s32 *)((u8 *)(p) + 0x20))     /* envelope volumes are multiplied by it */
#define SOUND_PART_NEAR(p) (*(f32 *)((u8 *)(p) + 0x24))       /* full volume up to this distance */
#define SOUND_PART_FAR(p) (*(f32 *)((u8 *)(p) + 0x28))        /* silent from this distance on */
#define SOUND_PART_POINTS(p) ((SoundEnvPoint *)((u8 *)(p) + 0x2c)) /* [SOUND_PART_POINTS_MAX] */

/* Sample references of a SoundDef's parts are resolved in place: SOUND_PART_SAMPLE = resolve(it, ctx); NULL =
 * failed. On a failure, on_fail(index of the failed part, def) undoes the parts resolved before it.
 * World_GetSoundSample is one (it ignores ctx); S32's StrList_FindFile (ctx: a StrList) is cast to it. */
typedef LibSoundSample *(*SoundSampleResolveFn)(s32 ref, const void *ctx);
typedef void (*SoundResolveFailFn)(s32 count, struct SoundDef *def);

/* A sound file (SoundDef_Load): a "PHI " chunk (version 5) holding the parts, then a "WAVE" chunk holding the
 * sample file names (a StrList, s32.h); each part's sample is the index of its name. Chunks follow each other at
 * 8 + size. */
#define SOUND_FILE_TAG 0x20494850u  /* "PHI " */
#define SOUND_FILE_VERSION 5
#define SOUND_NAMES_TAG 0x45564157u /* "WAVE" */

typedef struct SoundFileChunk {
    u32 tag;
    u32 size;                /* bytes after this header */
} SoundFileChunk;

typedef struct SoundFileHeader {
    SoundFileChunk chunk;    /* 0x00: SOUND_FILE_TAG */
    u32 version;             /* 0x08: SOUND_FILE_VERSION */
    s32 part_count;          /* 0x0c */
    u8 unknown_10[0x8];
} SoundFileHeader; /* 0x18 bytes; part_count SoundParts follow */

/* ---- Sound voices (S10's SoundVoice, g_soundVoices) ----
 * SoundVoice.state: free, playing, or paused (its channels stopped; SoundVoice_Resume makes it play again). A
 * voice's handles[i] is the channel handle of part i (SOUND_HANDLE_NONE = not playing). SoundVoice.age is the
 * g_gameTime of its first update (0 = not updated yet); Sound_AllocVoice takes over the oldest voice. */
#define SOUND_VOICE_FREE 0
#define SOUND_VOICE_PLAYING 1
#define SOUND_VOICE_PAUSED 2
#define SOUND_LISTENERS_MAX 4    /* listener slots of a voice (one per active view) */

/* SoundVoice fields S10 has not declared (v: a SoundVoice pointer). With several listeners each has a slot. */
#define SOUND_VOICE_DIST(v) ((f32 *)((u8 *)(v) + 0x14))     /* [SOUND_LISTENERS_MAX]: distance to the listener */
#define SOUND_VOICE_VEL(v) ((Vec3 *)((u8 *)(v) + 0x24))     /* velocity, from the position callback */
#define SOUND_VOICE_VIEW_POS(v) ((Vec3 *)((u8 *)(v) + 0x3c)) /* [SOUND_LISTENERS_MAX]: position seen by listener */

#define SOUND_SPEED 300.0f       /* Doppler: speed of sound (literal in SoundVoice_DopplerShift) */

/* ---- Scene control ---- */

/* g_sceneEndRequest: Game_RunFrame ends with S22's 8c022e04 while it is nonzero. On success the level records are
 * updated and GAME_FLAG_EXIT_CODE_2 is set; else GAME_FLAG_EXIT_CODE_3. */
#define SCENE_END_SUCCESS 0x1u
#define SCENE_END_FAILURE 0x2u

/* g_gameFlags bit set by Game_SetSceneStarted (s05.h's GAME_FLAG_SCENE_STARTED). The pause button's input map
 * action bit, cleared from InputMap.pressed by Game_Unpause so the press does not pause again. */
#define INPUT_ACTION_PAUSE 0x2u

/* Entities moved by another entity this frame (carried, linked or snapping, s04.h and s26.h bits):
 * World_RunEntityFrames skips their kind function and World_RunListAFollowers runs it afterwards. */
#define ENTITY_STATE_FOLLOWING \
    (ENTITY_STATE_SNAP_POS | ENTITY_STATE_SNAP_ROT | ENTITY_STATE_CARRIED | ENTITY_STATE_LINKED)
/* Set by S27's Entity_UpdateMesh(e, 2) after it relights the entity's mesh; World_RefreshMeshList calls it
 * for an entity with no events, and clears the bit while events arrive. GridNode_WakeEntities clears it on
 * entities with ENTITY_STATE_FLAG_800000. */
#define ENTITY_STATE_MESH_LIT 0x01000000u
#define ENTITY_STATE_FLAG_1000000 ENTITY_STATE_MESH_LIT /* old name */

/* EntityEvent.mark counts frames (Entity_ExpireEvents); an event is freed when it reaches this age. */
#define ENTITY_EVENT_MAX_AGE 12

/* ScriptSlot.flags bit (s03.h): Slots_RunScripts clears it after the main pass and, with SCRIPT_SLOT_PENDING,
 * runs the slot's script a second time. */
#define SCRIPT_SLOT_FLAG_2 0x2u

/* GameWorld word 0x1d0: the world's sound samples, by id - 1 (World_GetSoundSample; RES_SHARED_ID picks
 * g_sharedWorld's table). w: a GameWorld pointer. */
#define WORLD_SOUND_SAMPLES(w) (*(LibSoundSample **)((u8 *)(w) + 0x1d0))

/* Kamui's driver state (KmDriverState, g_kmDriverState) is in sdk.h. */


#endif
