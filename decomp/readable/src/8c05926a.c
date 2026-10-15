#include "game.h"

/* Builds dlg->full_path from the directory and the file name. A directory that does not
 * end in a path separator gets one first. */
void FileDlg_BuildPath(FileDialog *dlg)
{
    char *dir = dlg->dir;
    u32 len;

    len = strlen(dir);
    if (len > 2) {
        len = strlen(dir);
        if (dir[len - 1] != '\\') {
            strcat(dir, g_strLineBreaks + 0x84);
        }
    }
    Shc_StrCpyUnaligned(dlg->full_path, dir, (u32)(uintptr_t)dir);
    (void)strcat(dlg->full_path, dlg->name);
}
