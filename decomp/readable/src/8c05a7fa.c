#include "game.h"

/* Copies the path that the file dialog's pane holds into the buffer the value points at, then
   finishes the dialog's path with the file name part. Does nothing if the pane has no buffer. */
void FileDlg_SetPath(LibWindow *window, const char *path)
{
    u32 param_1 = (u32)(uintptr_t)path;
    s32 value = Lib_WindowItemGetValue(window, FILEDLG_PANE_ID);
    char *buffer;
    char *fileName;

    if (value == 0) {
        return;
    }

    buffer = (char *)(uintptr_t)value;
    strncpy(buffer, (const char *)(uintptr_t)param_1, 0xff);
    fileName = Path_GetFileName(buffer);
    Shc_StrCpyUnaligned((char *)(buffer + 0x300), (const char *)fileName, (u32)(uintptr_t)buffer);
    FileDlg_EnterDir((FileDialog *)(uintptr_t)value);
}
