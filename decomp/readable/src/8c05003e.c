#include "game.h"

/* Loads the animation file (.A5D) called name. Returns NULL for an empty name or for a file whose extension
 * is not .A5D; the latter sets g_fileError and g_fileErrorText. */
AnimFile *Anim_Load(const char *name)
{
    char message[0x400];
    char path[PATH_MAX_LEN];
    char *ext;
    char *fileName;

    if (name == NULL || name[0] == '\0') {
        return NULL;
    }

    Shc_StrCpyUnaligned(path, name, (u32)(uintptr_t)name);
    Path_AddDefaultExt(path, g_strA5dExt);
    ext = Path_GetExt(path);
    if (Str_CompareNoCase(g_strA5dExt, ext) != 0) {
        fileName = Path_GetFileName(path);
        sprintf(message, g_strAnimBadExt, (u32)(uintptr_t)fileName, (u32)(uintptr_t)g_strAnimSource, 336u);
        g_fileError = 9;
        sprintf(g_fileErrorText, g_strAnimUnknownFormat, (u32)(uintptr_t)message);
        return NULL;
    }

    sh4_set_r(8, sh4_r(8));
    return Anim_LoadA5D(path);
}
