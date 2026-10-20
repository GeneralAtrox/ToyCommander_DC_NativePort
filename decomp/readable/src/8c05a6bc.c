#include "game.h"

/* Enables or disables the items of a file dialog window, but only while dlg_id is the dialog it shows. */
void FileDlg_EnableItems(LibWindow *window, s32 dlg_id, u32 enabled)
{
    s32 item_value;
    s32 item_id;
    u8 *dialog;

    item_value = Lib_WindowItemGetValue(window, (s32)FILEDLG_PANE_ID);
    if (item_value == 0) {
        return;
    }

    dialog = (u8 *)(uintptr_t)(u32)item_value;
    if (*(u32 *)(dialog + 0x5a0) != (u32)dlg_id) {
        return;
    }

    window->state &= ~1u;

    for (item_id = 0x70000008; item_id <= 0x70000011; item_id++) {
        Lib_WindowItemSetEnabled(window, item_id, (s32)enabled);
    }
    Lib_WindowItemSetEnabled(window, (s32)FILEDLG_PANE_ID, (s32)enabled);
    for (item_id = 0x70000012; item_id < 0x7000002d; item_id++) {
        Lib_WindowItemSetEnabled(window, item_id, (s32)enabled);
    }

    window->state |= 1u;
}
