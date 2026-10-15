#include "game.h"

/* Enables or disables the items of the file dialog, but only if the dialog's
 * +0x5a0 field matches dlg_id. Bit 0 of the window state is cleared while the
 * items are updated and set again afterwards. */
void FileDlg_EnableItems(LibWindow *window, s32 dlg_id, u32 enabled)
{
    s32 pane_value;
    u8 *dlg;
    u32 *state;
    s32 item_id;

    pane_value = Lib_WindowItemGetValue(window, FILEDLG_PANE_ID);
    if (pane_value == 0) {
        return;
    }
    dlg = (u8 *)(uintptr_t)(u32)pane_value;
    if (*(s32 *)(dlg + 0x5a0) != dlg_id) {
        return;
    }

    state = (u32 *)((u8 *)window + 0x60);
    *state &= ~1u;

    Lib_WindowItemSetEnabled(window, FILEDLG_PANE_ID, (s32)enabled);
    Lib_WindowItemSetEnabled(window, FILEDLG_PANE2_ID, (s32)enabled);
    for (item_id = 0x7000000a; item_id <= 0x70000011; item_id++) {
        Lib_WindowItemSetEnabled(window, item_id, (s32)enabled);
    }
    Lib_WindowItemSetEnabled(window, FILEDLG_PANE_ID, (s32)enabled);
    Lib_WindowItemSetEnabled(window, 0x70000012, (s32)enabled);
    for (item_id = 0x70000013; item_id < 0x7000002d; item_id++) {
        Lib_WindowItemSetEnabled(window, item_id, (s32)enabled);
    }

    *state |= 1u;
}
