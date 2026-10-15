#include "game.h"

/* Selects path in the file dialog of the window: it must match the dialog's extension filters. The full path,
 * the file name and the directory are stored in the dialog, which is then refreshed. */
s32 FileDlg_SelectFile(LibWindow *window, const char *path)
{
    FileDialog *dlg;

    dlg = (FileDialog *)(uintptr_t)(u32)Lib_WindowItemGetValue(window, FILEDLG_PANE_ID);
    if (dlg == NULL) {
        return 0;
    }
    if (Path_MatchExtList(path, dlg->ext_list) == NULL) {
        return 0;
    }
    Shc_StrCpyUnaligned(dlg->full_path, path, (u32)(uintptr_t)path);
    Shc_StrCpyUnaligned(dlg->name, Path_GetFileName(dlg->full_path), (u32)(uintptr_t)dlg);
    Path_Split(dlg->full_path, g_fileDlgDrive, dlg->dir, NULL, NULL);
    FileDlg_Refresh(dlg);
    return 1;
}
