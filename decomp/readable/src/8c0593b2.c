#include "game.h"

/* Takes the first name from the list at param_1 + 0x200. If it is not the string at 0xe38 of g_strNullTexture
 * (ignoring case), gives the path at param_1 + 0x300 a default extension, skipping a leading '*' of the name.
 * Then changes into the directory at param_1 and calls FileDlg_Refresh. */
void FileDlg_EnterDir(FileDialog *dlg)
{
    s32 param_1 = (s32)(uintptr_t)dlg;
    char item[PATH_MAX_LEN];
    const char *list = (const char *)(uintptr_t)((u32)param_1 + 0x200u);
    char *path = (char *)(uintptr_t)((u32)param_1 + 0x300u);
    const char *expected = (const char *)g_strNullTexture + 0xe38;
    const char *name = item;

    if (Str_NextListItem(list, item) != NULL) {
        if (Str_CompareNoCase(item, expected) != 0) {
            if (item[0] == '*') {
                name = item + 1;
            }
            Path_AddDefaultExt(path, name);
        }
    }

    Fs_ChangeDir((const char *)(uintptr_t)(u32)param_1);
    FileDlg_Refresh((FileDialog *)(uintptr_t)param_1);
}
