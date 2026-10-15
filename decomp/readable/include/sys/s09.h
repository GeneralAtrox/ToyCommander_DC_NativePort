/* S09: the application shell. The main loop and quit handling, the game clock (hardware timer, pause and
 * save stack, frame timers, fps, blink), the pad slots and input maps, the mouse cursor, screen fades, the
 * system config flags, sound driver callbacks and the movie player. The demo player, script threads, the
 * spatial grid set-up and the game start-up are in s09_world.h. */
#ifndef S09_H
#define S09_H

#include "s29.h"
#include "s28.h"

/* ---- Application loop ---- */

/* A frame function of the main loop: given App_PollRunning's result; returning 1 ends the loop. */
typedef s32 (*AppFrameFn)(s32 running);
/* g_mainLoopFn / g_runFrameFn: App_MainLoop and App_RunFrame, installed by the SDK start-up. */
typedef void (*AppLoopFn)(AppFrameFn frame);
/* g_quitConfirmFn: asks whether to quit; nonzero = quit. */
typedef s32 (*QuitConfirmFn)(void);
/* g_gfxResetFn: resets the graphics with a background color (Lib_GfxResetWithBgColor). */
typedef void (*GfxResetFn)(u32 argb);

/* g_gameFlags bits S09 uses (the others are in s05.h, s06.h, s24.h). */
#define GAME_FLAG_EXIT_CODE_3 0x080u /* Game_GetExitCode returns 3 */
#define GAME_FLAG_EXIT_CODE_2 0x100u /* Game_GetExitCode returns 2 */
#define GAME_FLAG_FADE_OUT 0x800u    /* Screen_FadeOut is running */
#define GAME_FLAG_FADE_IN 0x1000u    /* Screen_FadeIn is running */

/* ---- Clock ---- */

#define CLOCK_TIMER_HZ 781250u /* Sy_TimerGetCount ticks per second (1.28 us per tick) */
#define CLOCK_FPS_WINDOW_MS 1000u /* Clock_Tick counts frames over this many ms */
#define CLOCK_BLINK_MS 400u    /* g_blinkPeriod's start value */
#define CLOCK_STACK_DEPTH 5    /* Clock_Save entries (g_clockStack) */
#define FIXED_FRAME_MS 8       /* frame length when a demo has ended (g_frameTicks) */

/* One Clock_Save entry (pushed on g_clockStack). */
typedef struct ClockState {
    u32 game_time;           /* 0x00: g_gameTime */
    u32 frame_ticks;         /* 0x04: g_frameTicks */
} ClockState; /* 8 bytes */

/* ---- System config (Sys_ReadConfig: g_sysConfigFlags) ---- */

#define SYSCFG_SOUND_MODE_0 0x00000001u /* Sy_CfgGetSoundMode gave 0 */
#define SYSCFG_COUNTRY_JAPAN 0x00000002u /* Sy_CfgGetCountry '0' */
#define SYSCFG_COUNTRY_USA 0x00000004u /* '1' */
#define SYSCFG_COUNTRY_EUROPE 0x00000008u /* '2' */
#define SYSCFG_LANG_JAPANESE 0x00000010u /* Sy_CfgGetLanguage SY_CFG_LANG_JAPANESE */
#define SYSCFG_LANG_ENGLISH 0x00000020u
#define SYSCFG_LANG_GERMAN 0x00000040u
#define SYSCFG_LANG_FRENCH 0x00000080u
#define SYSCFG_LANG_SPANISH 0x00000100u
#define SYSCFG_LANG_ITALIAN 0x00000200u
#define SYSCFG_LANG_MASK 0x000003f0u
#define SYSCFG_BROADCAST_NTSC 0x00010000u /* Sy_CfgGetBroadcast '0' */
#define SYSCFG_BROADCAST_PAL 0x00020000u /* '1' */
#define SYSCFG_BROADCAST_PAL_M 0x00040000u /* '2' */
#define SYSCFG_BROADCAST_PAL_N 0x00080000u /* '3' */
#define SYSCFG_VGA 0x00100000u /* syCblCheck gave SYE_CBL_VGA (the broadcast is not read then) */

/* ---- Pads ---- */

/* Dreamcast pad button bits (PAD_B, PAD_A, PAD_Y, PAD_X are in s06.h). */
#define PAD_START 0x0008u
#define PAD_UP 0x0010u
#define PAD_DOWN 0x0020u
#define PAD_LEFT 0x0040u
#define PAD_RIGHT 0x0080u
#define PAD_SKIP_MASK 0x803eu /* any of these skips the splash screens */

#define PAD_SLOT_COUNT 4
#define PAD_SLOT_ABSENT 0x80000000u /* PadSlot.type: allocated but no device; not polled */

/* One pad slot (g_pads). PadState (s06.h) is the same record, partly declared. */
typedef struct PadSlot {
    u32 held;                /* 0x00: PAD_* bits held (written by g_padReadFn) */
    u32 pressed;             /* 0x04: bits that went down this poll */
    u32 released;            /* 0x08: bits that went up this poll */
    f32 stick_x;             /* 0x0c: analog stick */
    f32 stick_y;             /* 0x10 */
    u32 unknown_14;
    f32 trigger;             /* 0x18: analog triggers */
    f32 trigger_b;           /* 0x1c */
    u32 unknown_20;
    u32 caps;                /* 0x24: capability bits (PadRequirement.caps) */
    u32 type;                /* 0x28: device type bits; 0 = free slot; PAD_SLOT_ABSENT */
    u32 port;                /* 0x2c: given to Pad_AllocSlot */
} PadSlot; /* 0x30 bytes */

/* What a pad must have to be usable (Pad_IsCompatible). */
typedef struct PadRequirement {
    u32 type_mask;           /* 0x00: any of these PadSlot.type bits */
    u32 caps;                /* 0x04: all of these PadSlot.caps bits */
} PadRequirement;

/* Pad_IsCompatible results as the status words count them (Pad_GetStatus). */
#define PAD_STATUS_NONE 0
#define PAD_STATUS_UNSUPPORTED 1
#define PAD_STATUS_READY 2

typedef void (*PadReadFn)(PadSlot *pad);   /* g_padReadFn: fills held, the sticks and triggers */
typedef const char *(*PadNameFn)(s32 index); /* g_padNameFn */
typedef void (*InputHookFn)(void *arg);    /* g_inputHookFn: called with 0 by Movie_PollAbort */

/* ---- Mouse ---- */

/* g_mouseButtons (S16, 8c0fc48c) bits; InputBinding.buttons for INPUT_DEVICE_MOUSE. */
#define MOUSE_LEFT 0x1u
#define MOUSE_RIGHT 0x2u
#define MOUSE_MIDDLE 0x4u
/* The pad buttons that act as each mouse button (Mouse_Update, g_mousePad's held bits). */
#define MOUSE_PAD_LEFT 0x20004u
#define MOUSE_PAD_RIGHT 0x10002u
#define MOUSE_PAD_MIDDLE 0x600u

/* ---- Input maps ---- */

/* Bindings read together into action bits (InputMap_Update). */
typedef struct InputMap {
    InputBinding *bindings;  /* 0x00: InputBinding.unknown_00 is the action bit(s) */
    s32 count;               /* 0x04 */
    u32 held;                /* 0x08: action bits held */
    u32 pressed;             /* 0x0c: went down this update */
    u32 released;            /* 0x10: went up this update */
} InputMap; /* 0x14 bytes */

/* A control preset (g_inputPresets): bindings copied into the player maps. */
typedef struct InputPreset {
    const InputBinding *bindings; /* 0x00 */
    s32 count;               /* 0x04 */
    u32 size;                /* 0x08: bytes of bindings (count * 0x10) */
    s32 kind;                /* 0x0c: stored in g_inputPresetKind */
} InputPreset; /* 0x10 bytes */

#define INPUT_PRESET_COUNT 16
#define INPUT_PLAYER_BINDINGS 19 /* bindings per player map */

/* Viewport words S29 has not declared: the pad status and the player's input map. */
#define VIEWPORT_PAD_STATUS(vp) (*(s32 *)((u8 *)(vp) + 0x218)) /* PAD_STATUS_* */
#define VIEWPORT_INPUT_MAP(vp) (*(InputMap **)((u8 *)(vp) + 0x220))
/* Viewport.pad as the full pad record. */
#define VIEWPORT_PAD_SLOT(vp) ((PadSlot *)(void *)(vp)->pad)

/* ---- Screen fades ---- */

/* A fade to or from a color (g_screenFade). */
typedef struct Fade {
    u32 start_time;          /* 0x00: g_gameTime at Fade_Init */
    u32 duration;            /* 0x04: ms (Fade_Init: 0 = FADE_DEFAULT_DURATION) */
    u32 argb;                /* 0x08: color; its alpha byte is replaced by the fade's */
    f32 depth;               /* 0x0c: sprite depth of the full-screen quad */
    f32 rate;                /* 0x10: alpha per ms (255 / duration) */
    u32 start_alpha;         /* 0x14: argb's alpha byte when the fade started */
    u32 flags;               /* 0x18: FADE_* */
} Fade; /* 0x1c bytes */

#define FADE_IN_DONE 0x1u      /* Fade_StepIn reached alpha 0 */
#define FADE_OUT_DONE 0x2u     /* Fade_StepOut reached alpha 255 */
#define FADE_IN_RUNNING 0x4u
#define FADE_OUT_RUNNING 0x8u
#define FADE_MAX_ALPHA 255
#define FADE_DEFAULT_DURATION 5u
#define FADE_SCREEN_DEPTH 0.99999988f /* Screen_FadeOut / Screen_FadeIn: the nearest depth */

/* g_screenFadeDoneFn: called once when the screen fade ends. */
typedef void (*FadeDoneFn)(Fade *fade);

/* ---- Movie player ---- */

/* Movie_Play keeps a LibMoviePlayer (opaque, sdk_lib.h) on the stack; the words it sets. */
#define MOVIE_PLAYER_SIZE 0x254
#define MOVIE_PLAYER_PATH(p) ((char *)(p) + 0xbc)
#define MOVIE_PLAYER_BUFFER_BYTES(p) (*(u32 *)((u8 *)(p) + 0x1dc))
#define MOVIE_PLAYER_VALUE_214(p) (*(u32 *)((u8 *)(p) + 0x214))
#define MOVIE_BUFFER_BYTES 0x100000u
#define MOVIE_VALUE_214 6u

#include "s09_world.h"

#endif
