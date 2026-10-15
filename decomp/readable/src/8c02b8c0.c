#include "game.h"

/* Str_CompareNoCaseN gets the name, the prefix and the length in r4..r6 (the length is the third argument). */
static s32 Vmu_NameHasPrefix(char *name)
{
    return Str_CompareNoCaseN((u32)(uintptr_t)name, g_strVmuFilePrefix, (const char *)(uintptr_t)8u) == 0;
}

/* Looks through the card's files for one of this game's. Sets the drive's usable flag when it finds one. */
static s32 Vmu_FindGameFile(s32 drive, u32 *usable)
{
    char name[VMU_FILE_NAME_LEN];

    if (Menu_VmuFindFirst(drive, name) != 0) {
        return 0;
    }
    while (!Vmu_NameHasPrefix(name)) {
        if (Menu_VmuFindNext(drive, name) != 0) {
            return 0;
        }
    }
    *usable = 1;
    return 1;
}

/* Draws the menu's memory card slot for drive at (x, y). A drive that is not ready draws nothing. A drive is
 * usable when the card holds one of this game's files or has enough free blocks; the selected drive moves to
 * the first usable one. An unusable drive shows the full-card sprite. */
s32 Menu_DrawVmuSlot(s32 x, s32 y, s32 angle, s32 drive)
{
    VmuDrive *vmu;
    u32 *usable;
    s32 marked = 0;
    f32 fx = (f32)y;
    f32 fy = (f32)x;
    JointPose *poses = 0;

    vmu = Vmu_GetDrive(drive);
    usable = &g_vmuSlotUsable[drive];
    *usable = 0;
    if ((vmu->flags & VMU_DRIVE_READY) == 0) {
        return 0;
    }

    if (Menu_VmuFileExists(drive, g_strVmuTempFileName) != 0) {
        marked = Vmu_FindGameFile(drive, usable);
        if (*usable == 0 && (u32)Menu_VmuFreeBytes(drive) >= 1024u) {
            *usable = 1;
            marked = 1;
        }
    } else if ((u32)Menu_VmuFreeBytes(drive) >= 4096u) {
        marked = Vmu_FindGameFile(drive, usable);
    }
    if (*usable == 0 && (u32)Menu_VmuFreeBytes(drive) >= 5120u) {
        *usable = 1;
    }

    if (g_vmuSelectedDrive < 0 || g_vmuSlotUsable[g_vmuSelectedDrive] == 0) {
        if (*usable != 0) {
            g_vmuSelectedDrive = drive;
        }
    }

    Menu_SetPerspective(x, y, 100, 100, 4000);
    Camera_SetOrbit(&g_menuVmuNode.node.node.xform.pos, 14383, angle, 0, 400.0f);
    if (g_vmuSelectedDrive == drive) {
        Anim_Advance(&g_menuVmuNode.node.node, g_gameTime);
        poses = ANIM_CTRL_POSES(g_menuVmuNode.ctrl);
    }
    MeshNode_DrawShared(&g_menuVmuNode.node.node, poses);

    if (*usable == 0) {
        Menu_DrawSprite(&g_menuVmuFullSprite, g_menuVmuFullSprite.texture, 0xffffffffu, 0,
                        fy + 20.0f, fx + 20.0f, fy + 80.0f, fx + 80.0f, 0.96f);
        return 0;
    }
    if (!marked) {
        return 1;
    }

    Menu_DrawSprite(&g_menuMarkSprites[3], g_menuMarkSprites[3].texture, 0xffffffffu, 0,
                    fy + 30.0f, fx + 50.0f, fy + 70.0f, fx + 130.0f, 0.98999995f);
    return 1;
}
