#include "game.h"

/* Handles an event of a file dialog window. The dialog is the window's item 0x7000000a value. item_id -1 ends a
 * splitter drag; item 0x7000000a with the 0x200 event bit copies the selected filter into the dialog and
 * refreshes it. */
void FileDlg_HandleEvent(LibWindow *window, s32 item_id)
{
    LibWindow *target;
    u32 events;
    s32 dlgValue;
    FileDialog *dlg;
    u8 *list;
    s32 selected;
    char **filters;

    target = window;
    if (target == NULL) {
        target = g_libActiveWindow;
    }
    events = 0;
    if (target != NULL) {
        events = target->events;
    }

    dlgValue = Lib_WindowItemGetValue(window, 0x7000000a);
    if (dlgValue == 0) {
        return;
    }
    dlg = (FileDialog *)(uintptr_t)(u32)dlgValue;

    if (item_id == -1 && g_fileDlgSplitDrag != 0) {
        LibWindow *dlgWindow = (LibWindow *)dlg->window;

        dlgWindow->state &= ~0x2u;
        StripHead_SetCurrent(&g_fileDlgSavedHead);
        g_fileDlgSplitDrag = 0;
    }

    if (item_id != 0x7000000a || (events & 0x200u) == 0) {
        return;
    }

    list = (u8 *)dlg->list;
    selected = *(s32 *)(list + 0x10);
    if (selected != -1) {
        filters = dlg->filters;
        Shc_StrCpyUnaligned(dlg->ext_list, filters[selected], (u32)(uintptr_t)window);
        FileDlg_Refresh(dlg);
    }

    if (window == g_libCaptureWindow) {
        Lib_WindowReleaseCapture();
    }

    window->style |= 0x400u;
    g_libWindowsDirty = 1;
    Lib_WindowBringToFront((LibWindow *)dlg->window);
}
