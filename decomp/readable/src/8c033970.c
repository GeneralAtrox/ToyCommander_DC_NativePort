#include "game.h"

/* Clears the save buffers and the VMU state, fills the VMU icon descriptor with the
 * "TOY_COMM." file tag and the icon and eyecatch images, and shows the boot LCD picture. */
void Save_Init(void)
{
    VmsIconDesc *icon_desc = &g_vmuIconDesc;
    const char file_tag[10] = { 'T', 'O', 'Y', '_', 'C', 'O', 'M', 'M', '.', '\0' };
    u32 i;

    Mem_Zero(g_progressFlags, sizeof(g_progressFlags));
    g_progressFlags[0] = 5;

    Mem_Zero(&g_settingsSaved, SAVE_SETTINGS_SIZE);
    Mem_Zero(&g_progressSaved, SAVE_PROGRESS_SIZE);

    Vmu_Init();

    Mem_Zero(icon_desc, sizeof(VmsIconDesc));
    for (i = 0; i < sizeof(file_tag); i++) {
        icon_desc->file_tag[i] = file_tag[i];
    }

    icon_desc->icon_count = 1;
    icon_desc->anim_speed = 0;
    icon_desc->palette = g_vmuIconPalette;
    icon_desc->icons[0] = Bmp_Load4bpp(g_vmuIconBmp, g_vmuIconPalette);
    Vms_SetIconDesc(icon_desc);

    g_vmuEyecatchPixels = Bmp_Load4bpp(g_vmuEyecatchBmp, g_vmuEyecatchPalette);

    VmuLcd_SetImage(0, g_vmuLcdImage);
    VmuLcd_Copy(1, 0);
    VmuLcd_Copy(2, 0);
    VmuLcd_Copy(3, 0);
    VmuLcd_UpdateAll();

    g_optStereo = (s32)(g_sysConfigFlags & 1u);
    g_altDisplayAtBoot = (s32)(g_displayAltMode != 0u);
}
