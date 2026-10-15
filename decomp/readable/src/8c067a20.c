#include "game.h"

/* Copies the app id, file tag, palette and icon pointers of desc into the VMS header template
 * and the icon table, and returns the icon table. */
const void **Vms_SetIconDesc(const VmsIconDesc *desc)
{
    VmsHeader *header = &g_vmsHeaderTemplate;
    s32 count;
    s32 i;

    strncpy(header->app_id, desc->app_id, VMS_APP_ID_LEN);
    Shc_StrCpyUnaligned(g_vmsFileTag, desc->file_tag, (u32)(uintptr_t)desc);

    header->icon_count = (s16)desc->icon_count;
    if (header->icon_count < 2) {
        header->anim_speed = 0;
    }

    Mem_Copy(header->palette, desc->palette, sizeof(header->palette));

    count = header->icon_count;
    for (i = 0; i < count; i++) {
        g_vmsIcons[i] = desc->icons[i];
    }
    for (; i < VMS_ICON_MAX; i++) {
        g_vmsIcons[i] = 0;
    }

    return g_vmsIcons;
}
