#include "game.h"

/* Allocates and clears a file dialog, and creates its 0x8c-byte popup window with the pane id set.
 * Returns NULL, and frees the dialog, when either allocation fails. */
FileDialog *FileDlg_Create(void)
{
    FileDialog *dialog;
    LibWindow *popup;

    dialog = (FileDialog *)Mem_AllocAligned((u32)sizeof(FileDialog));
    if (dialog == NULL) {
        return NULL;
    }

    Mem_Zero(dialog, (u32)sizeof(FileDialog));
    dialog->focus_id = FILEDLG_PANE_ID;

    popup = (LibWindow *)Mem_AllocAligned(0x8c);
    dialog->popup = popup;
    if (popup == NULL) {
        Mem_FreeAligned(dialog);
        return NULL;
    }

    return dialog;
}
