/* S22 (part 2): the VMU save files (settings and progress), the VMS file header and the VMU LCD screens. */
#ifndef S22_SAVE_H
#define S22_SAVE_H

/* ---- Save jobs (g_saveJob) run by Save_Update, one step per frame ---- */
#define SAVE_JOB_NONE 0
#define SAVE_JOB_LOAD 1              /* Save_StartLoad: load the settings file, then the progress file */
#define SAVE_JOB_SETTINGS 2          /* Save_StartSaveSettings */
#define SAVE_JOB_PROGRESS 3          /* Save_StartSaveProgress */
#define SAVE_JOB_NEW_GAME 4          /* Save_NewGame: like SAVE_JOB_LOAD after resetting the progress */
#define SAVE_JOB_ALL 5               /* Save_StartSaveAll: settings, then progress */
#define SAVE_STEP_CHECK_TIME (-1)    /* g_saveStep: compare the settings file time with g_settingsFileTime */

/* g_saveStatus: the result of the current VMU operation (Save_OnWriteDone, the Save_* steps) */
#define SAVE_STATUS_FAILED (-1)
#define SAVE_STATUS_BUSY 0
#define SAVE_STATUS_DONE 1

/* ---- Saved data ---- */
#define SAVE_LEVEL_GROUPS 7          /* level groups 1..7 (g_levelRecords[group * 8 + number]) */
#define SAVE_LEVELS_PER_GROUP 7
#define SAVE_BONUS_LEVELS 2          /* g_levelRecords[64], [65] */
#define SAVE_TIMED_LEVELS 51         /* 7 * 7 + 2 */
#define SAVE_RECORD_TIMES 5          /* LevelRecord.times / names entries */
#define SAVE_PROGRESS_VERSION 1      /* ProgressSave.version */
#define SAVE_PROGRESS_SIZE 0x180
#define SAVE_SETTINGS_SIZE 0x580
#define SAVE_TIME_UNIT 10            /* SettingsSave.times are ms / 10 (Shc_DivU32) */

/* The progress file ("TOY_COMM." + player name): best times, unlocked levels, controls, main menu state. */
typedef struct ProgressSave {
    u32 best_times[SAVE_LEVEL_GROUPS][SAVE_LEVELS_PER_GROUP]; /* 0x00: LevelRecord.unknown_20 of each level */
    u32 bonus_times[SAVE_BONUS_LEVELS];   /* 0xc4: the same for g_levelRecords[64], [65] */
    u16 progress[8];                      /* 0xcc: g_progressFlags */
    u16 progress_mask;                    /* 0xdc: g_progressMask */
    u8 control_preset;                    /* 0xde: g_controlPreset */
    u8 bonus_weapon;                      /* 0xdf: g_bonusWeaponUnlocked */
    u8 invert_a;                          /* 0xe0: g_optInvertYA */
    u8 invert_b;                          /* 0xe1: g_optInvertYB */
    u8 reverse_steer;                     /* 0xe2: g_optReverseSteer */
    u8 version;                           /* 0xe3: SAVE_PROGRESS_VERSION */
    s32 main_menu_angle;                  /* 0xe4: g_mainMenuAngle */
    s32 main_menu_last;                   /* 0xe8: g_mainMenuLast */
    s32 record_index;                     /* 0xec: g_menuRecordIndex */
    s32 main_menu_cursor;                 /* 0xf0: g_mainMenuCursor */
    u8 unknown_f4[0x8c];
} ProgressSave; /* 0x180 bytes */

/* The settings file "TOY_COMM.___": options, the record tables, screen margins, language. */
typedef struct SettingsSave {
    u8 music_track;                       /* 0x000: g_optMusicTrack */
    u8 music_volume;                      /* 0x001: g_optMusicVolume */
    u8 widescreen;                        /* 0x002: g_optWidescreen */
    u8 split_vertical;                    /* 0x003: g_optSplitVertical */
    char name[4];                         /* 0x004: g_vmuPlayerName */
    u16 times[SAVE_TIMED_LEVELS][SAVE_RECORD_TIMES]; /* 0x008: LevelRecord.times / SAVE_TIME_UNIT */
    char names[SAVE_TIMED_LEVELS][SAVE_RECORD_TIMES][3]; /* 0x206: LevelRecord.names (3 characters each) */
    u8 unknown_503[0x1];
    s32 margins[4];                       /* 0x504: g_screenMargins */
    s8 language;                          /* 0x514: g_savedLanguage */
    u8 alt_display;                       /* 0x515: g_optAltDisplay */
    u8 unknown_516[0x6a];
} SettingsSave; /* 0x580 bytes */

/* ---- VMS file header (the Dreamcast VMU file format), built by Vms_BuildFile ---- */
#define VMS_DESC_LEN 16
#define VMS_BOOT_DESC_LEN 32
#define VMS_APP_ID_LEN 16
#define VMS_HEADER_SIZE 0x80
#define VMS_ICON_SIZE 0x200          /* one 32x32 4-bit icon */
#define VMS_ICON_MAX 3
#define VMS_PALETTE_SIZE 0x20        /* 16 ARGB4444 colours */
#define VMS_EYECATCH_NONE 0
#define VMS_EYECATCH_TRUECOLOR 1     /* 0x1f80 bytes of pixels */
#define VMS_EYECATCH_256 2           /* 0x11c0 bytes */
#define VMS_EYECATCH_16 3            /* 0x800 bytes: VMS_PALETTE_SIZE + VMS_EYECATCH_16_PIXELS */
#define VMS_EYECATCH_16_PIXELS 0x7e0
#define VMS_BLOCK_SIZE 0x200         /* the file size is rounded up to blocks */

typedef struct VmsHeader {
    char vms_desc[VMS_DESC_LEN];          /* 0x00: shown in the VMU file list */
    char boot_desc[VMS_BOOT_DESC_LEN];    /* 0x10: shown in the Dreamcast file manager */
    char app_id[VMS_APP_ID_LEN];          /* 0x30 */
    s16 icon_count;                       /* 0x40 */
    s16 anim_speed;                       /* 0x42 */
    s16 eyecatch_type;                    /* 0x44: VMS_EYECATCH_* */
    u16 crc;                              /* 0x46 */
    u32 data_size;                        /* 0x48: bytes after the header, icons and eyecatch */
    u8 unknown_4c[0x14];
    u16 palette[16];                      /* 0x60: icon palette */
} VmsHeader; /* 0x80 bytes; the icons follow, then the eyecatch, then the data */

/* What Vms_SetIconDesc copies into g_vmsHeaderTemplate, g_vmsFileTag and g_vmsIcons. */
typedef struct VmsIconDesc {
    char app_id[VMS_APP_ID_LEN];          /* 0x00 */
    char file_tag[12];                    /* 0x10: copied to g_vmsFileTag */
    s32 icon_count;                       /* 0x1c */
    s32 anim_speed;                       /* 0x20 */
    const u16 *palette;                   /* 0x24: 16 colours */
    const void *icons[VMS_ICON_MAX];      /* 0x28: VMS_ICON_SIZE bytes each */
} VmsIconDesc; /* 0x34 bytes */

/* ---- VMU LCD screens: one per controller, driving its two sockets (pd ports port * 6 + 1 and + 2) ---- */
#define VMU_LCD_COUNT 4              /* Vmu_Init clears 4 * 0x614 bytes and sets ports 1/2, 7/8, 13/14, 19/20 */
#define VMU_LCD_WIDTH 48
#define VMU_LCD_HEIGHT 32
#define VMU_LCD_PIXELS 0x600         /* 48 * 32, one byte per pixel */
#define VMU_LCD_PIXEL_ON 8           /* VmuLcd_SetImage writes 8 for a 0 source byte, else 0 */
#define VMU_LCD_DIRTY 0x1u           /* VmuLcd.flags: pixels changed; VmuLcd_UpdateAll writes them */
#define VMU_LCD_PORT_A 0x2u          /* the LCD at port_a is ready */
#define VMU_LCD_PORT_B 0x4u          /* the LCD at port_b is ready */
#define VMU_LCD_SHOWN 0x8u           /* the image is shown (VmuLcd_Clear(lcd, 0) hides it) */
#define VMU_LCD_ROTATED 3            /* VmuLcd.rotation when pdVmsLcdGetDirection gives 1 */

typedef struct VmuLcd {
    u32 flags;                            /* 0x00: VMU_LCD_* */
    s32 port_a;                           /* 0x04: pd port of the first socket */
    s32 port_b;                           /* 0x08: pd port of the second socket */
    s32 rotation;                         /* 0x0c: VmuLcd_GetRotation, passed to pdVmsLcdWrite */
    s32 result;                           /* 0x10: last nonzero pdVmsLcdWrite result */
    u8 pixels[VMU_LCD_PIXELS];            /* 0x14 */
} VmuLcd; /* 0x614 bytes */

/* g_fsTrayHook: called by Fs_OnError when the drive tray is opened; 1 means exit to the boot ROM. */
typedef s32 (*FsTrayHookFn)(void);
#define FS_ERR_TRAY_OPEN (-0x17)     /* Fs_OnError err values that call g_fsTrayHook */
#define FS_ERR_NO_DISC (-0x21)

#endif
