/* S07: front-end screens (menus, results, name entry, VMU pages), the MeshNode animation helpers, light lists,
 * VMU file access and a few math and draw helpers. Shared front-end globals: s03.h (MenuActors, MenuItem,
 * MenuIconNode, LevelRecord). Entity, RigidBody and Viewport are declared later (s29*.h): use struct tags here. */
#ifndef S07_H
#define S07_H

struct Entity;
struct RigidBody;
struct Viewport;

/* ---- LibAnimCtrl words (the type is opaque in sdk_lib.h; ANIM_CTRL_FLAGS, _MOTION, _BLEND are in s03.h) ---- */
#define ANIM_CTRL_JOINTS_SHOWN(c) (*(u32 *)((u8 *)(c) + 0x38)) /* min(ANIM_CTRL_JOINT_LIMIT, mesh->count_18) */
#define ANIM_CTRL_JOINT_LIMIT(c) (*(u32 *)((u8 *)(c) + 0x3c))
#define ANIM_CTRL_POSE_BLOCK(c) (*(u8 **)((u8 *)(c) + 0x44))   /* poses start at + ANIM_POSE_BLOCK_POSES */
#define ANIM_CTRL_START_TIME(c) (*(u32 *)((u8 *)(c) + 0x4c))
#define ANIM_POSE_BLOCK_POSES 8                                  /* JointPose [0] whole model, [1 + i] joint i */
#define ANIM_CTRL_POSES(c) ((JointPose *)(ANIM_CTRL_POSE_BLOCK(c) + ANIM_POSE_BLOCK_POSES))
#define ANIM_CTRL_ENDED 0x2u           /* ANIM_CTRL_FLAGS bit (Anim_Advance result): the motion reached its end */
/* Its three pose buffers (0x2f0 bytes from +0x60 each: an 8-byte header, then ENTITY_POSE_COUNT JointPoses).
 * ANIM_CTRL_POSE_BUF(c, i) is buffer i's JointPose array (i = 0..2), as JointPoses_Reset takes it. */
#define ANIM_CTRL_POSE_BUF_COUNT 3
#define ANIM_CTRL_POSE_BUF(c, i) ((JointPose *)((u8 *)(c) + 0x68 + (i) * 0x2f0))

/* ---- Front-end models: a MenuIconNode (s03.h) with its animations and a LibAnimCtrl (node.node.data_38) ---- */
typedef struct MenuAnimModel {
    MenuIconNode node;                 /* 0x000 */
    void *anim_b;                      /* 0x04c: Menu_BindAnim slot (second of a pair) */
    void *anim_a;                      /* 0x050 */
    u8 ctrl[LIB_ANIM_CTRL_SIZE];       /* 0x054: a LibAnimCtrl */
} MenuAnimModel; /* 0x98c bytes */

typedef struct MenuAnimNode {
    MenuIconNode node;                 /* 0x000 */
    void *anim;                        /* 0x04c */
    u8 ctrl[LIB_ANIM_CTRL_SIZE];       /* 0x050: a LibAnimCtrl */
} MenuAnimNode; /* 0x988 bytes */

typedef struct MenuCtrlNode {
    MenuIconNode node;                 /* 0x000 */
    u8 ctrl[LIB_ANIM_CTRL_SIZE];       /* 0x04c: a LibAnimCtrl */
} MenuCtrlNode; /* 0x984 bytes */

/* The body sequence of Menu_DrawBodySequence (g_menuSlotBody2D/67/70 animated step by step). */
typedef struct MenuSequence {
    void *anims[6];                    /* 0x000: Menu_BindAnim slots 0x68..0x6d */
    void *anim_6e;                     /* 0x018 */
    void *anim_6f;                     /* 0x01c */
    s32 step;                          /* 0x020: 1..9, advanced when the step's animation ends */
    void *anim_71;                     /* 0x024 */
    u8 ctrl[LIB_ANIM_CTRL_SIZE];       /* 0x028: a LibAnimCtrl for the second body */
} MenuSequence; /* 0x960 bytes */

/* A Light in a 0x100-byte block (Menu_SetupLight and Hud_DrawDirectionArrow clear the whole block). Light_Init
 * clears 0x100 bytes, so every light that is not part of an Emitter is one of these, on the stack too. */
typedef struct LightBlock {
    Light light;                       /* 0x00 */
    u8 unknown_74[0x8c];
} LightBlock; /* 0x100 bytes */

/* ---- g_menuFlags bits (MENU_FLAG_ACTOR_POS 0x20 is in s03.h). Menu_DrawFrontEnd draws the screen whose bit is
 * set and clears most bits after drawing; S22 sets them. */
#define MENU_FLAG_OVERLAY 0x00000001u        /* Menu_DrawOverlay */
#define MENU_FLAG_LEVEL_SELECT 0x00000010u   /* Menu_DrawLevelSelect */
#define MENU_FLAG_MAIN_MENU 0x00000040u      /* Menu_DrawMainMenu */
#define MENU_FLAG_NAME_ENTRY 0x00000080u     /* NameEntry_Draw */
#define MENU_FLAG_HELP_PAGE 0x00000100u      /* Menu_DrawHelpPage */
#define MENU_FLAG_DISPLAY_OPTIONS 0x00000200u /* Menu_DrawDisplayOptions (S22) */
#define MENU_FLAG_MARGIN_EDITOR 0x00000800u  /* Hud_DrawMarginEditor */
#define MENU_FLAG_SOUND_OPTIONS 0x00001000u /* Menu_DrawSoundOptions (S22) */
#define MENU_FLAG_SLIDER 0x00002000u         /* set by Menu_DrawSlider for the selected slider */
#define MENU_FLAG_PLAYER_SELECT 0x00004000u  /* Menu_DrawPlayerSelect */
#define MENU_FLAG_VIEWER_LIST 0x00008000u    /* Menu_DrawLevelInfo (S22); also hides Menu_DrawSlotViewer's record time */
#define MENU_FLAG_MATCH_SETUP 0x00010000u    /* Menu_DrawMatchSetup (S22) */
#define MENU_FLAG_SLOT_BODY 0x00020000u      /* Menu_DrawSlotBody (kept set) */
#define MENU_FLAG_VIEWPORT_SCORES 0x00040000u /* Menu_DrawViewportScores */
#define MENU_FLAG_NAME_ALT_TEXT 0x00080000u  /* NameEntry_Draw shows the other title; it clears the bit */
#define MENU_FLAG_LEVEL_RESULT 0x00100000u   /* Menu_DrawLevelResult */
#define MENU_FLAG_VMU_SELECT 0x00200000u     /* Menu_DrawVmuSelect */
#define MENU_FLAG_VMU_FILES 0x00400000u      /* Menu_DrawVmuFileList */
#define MENU_FLAG_ACTOR_INFO 0x00800000u     /* Menu_DrawActorInfo */
#define MENU_FLAG_ACTOR_INFO_TEXT 0x01000000u /* Menu_DrawActorInfo adds the actor texts */
#define MENU_FLAG_VMU_MESSAGE 0x02000000u    /* Menu_DrawVmuMessage */
#define MENU_FLAG_BLANK 0x04000000u          /* Menu_DrawBlank */
#define MENU_FLAG_SLOT_VIEWER 0x08000000u    /* Menu_DrawSlotViewer */
#define MENU_FLAG_10000000 0x10000000u       /* cleared by Menu_DrawOverlay */
#define MENU_FLAG_SEQUENCE 0x20000000u       /* Menu_DrawBodySequence, drawn alone */
#define MENU_FLAG_CHOICE_ICONS 0x40000000u   /* Menu_DrawChoiceIcons */
#define MENU_FLAG_MATCH_RESULT 0x80000000u   /* Menu_DrawMatchResult */
/* Earlier names of three bits, kept for existing code. */
#define MENU_FLAG_0200 MENU_FLAG_DISPLAY_OPTIONS
#define MENU_FLAG_1000 MENU_FLAG_SOUND_OPTIONS
#define MENU_FLAG_10000 MENU_FLAG_MATCH_SETUP

/* ---- HUD icons: g_hudIconTextures[slot], loaded by texture slots 0x72..0x76 ---- */
#define HUD_ICON_COUNT 5
#define HUD_ICON_TEAM_MARKER 1               /* blinks in the score panel; Hud_DrawTeamMarker draws it */

/* ---- Name entry ---- */
#define NAME_ENTRY_KEY_END 0x27              /* g_nameEntryKey: the end key */
#define NAME_ENTRY_NAME_LEN 3                /* g_nameEntryName characters */

/* ---- Help pages: g_helpPageTexts[page] holds 6 g_textStrings indices ---- */
#define HELP_PAGE_LINES 6
#define HELP_PAGE_MAX 16

/* ---- VMU access (memory card drives 0..7, wrapping the SDK's bu* calls) ---- */
#define VMU_DRIVE_COUNT 8
#define VMU_DRIVE_READY 0x4u                 /* VmuDrive.flags: a usable card (Menu_DrawVmuSlot) */
#define VMU_OP_PROGRESS_A 7                  /* VmuDrive.op values Vmu_OnProgress reports to progress_fn */
#define VMU_OP_PROGRESS_B 11
#define VMU_OP_PROGRESS_C 12
#define VMU_FILE_NAME_LEN 16                 /* g_vmuFileNames entry */
#define VMU_FILE_PREFIX_LEN 9                /* the game's file name prefix; the player name follows it */
#define VMU_FILE_MAX 100

/* BuDiskInfo (sdk.h) words in its unknown_22 gap. */
#define VMU_INFO_FREE_BLOCKS(i) (*(u16 *)((u8 *)(i) + 0x26))
#define VMU_INFO_BLOCK_SIZE(i) (*(u16 *)((u8 *)(i) + 0x2c))

typedef void (*VmuProgressFn)(s32 drive, s32 count, s32 max);
typedef void (*VmuDoneFn)(s32 drive, s32 result);

/* One drive's state (g_vmuDrives); S22 owns the code that starts operations. */
typedef struct VmuDrive {
    s32 drive;                         /* 0x00 */
    u32 flags;                         /* 0x04: VMU_DRIVE_* (bits 0..2) */
    s32 op;                            /* 0x08: current operation (VMU_OP_*) */
    u32 max;                           /* 0x0c: progress total */
    u32 count;                         /* 0x10: progress so far */
    s32 result;                        /* 0x14: last operation's result */
    BuDiskInfo info;                   /* 0x18: VMU_INFO_FREE_BLOCKS, VMU_INFO_BLOCK_SIZE */
    VmuProgressFn progress_fn;         /* 0x50 */
    VmuDoneFn done_fn;                 /* 0x54: NULL: the caller waits for the operation */
    void *buffer;                      /* 0x58 */
} VmuDrive; /* 0x5c bytes */

#endif
