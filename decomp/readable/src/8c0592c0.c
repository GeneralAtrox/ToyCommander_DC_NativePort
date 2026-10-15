#include "game.h"

/* Re-reads the dialog's directory into both file lists and updates the file count and selection. */
void FileDlg_Refresh(FileDialog *dlg)
{
    LibFileBrowser *browser;
    LibFileBrowser *browser2;

    if (g_fsUseGdrom == 0) {
        Lib_HostGetCwd(dlg->dir, 256);
    } else {
        Fs_GetCurrentDir(dlg->dir, 256);
    }
    FileDlg_BuildPath(dlg);

    browser = (LibFileBrowser *)dlg->browser;
    if (browser != NULL) {
        Lib_FileBrowserSetPath(browser, dlg->dir, dlg->ext_list);
        sprintf(dlg->status_text, g_strFileCountFmt, browser->item_count);
        Lib_FileBrowserSelectByName(browser, dlg->name);
    }

    browser2 = (LibFileBrowser *)dlg->browser2;
    if (browser2 != NULL) {
        browser2->flags &= ~0x20u;
        browser2->flags |= browser->flags & 0x20u;
        Lib_FileBrowserSetPath(browser2, dlg->dir, dlg->ext_list);
    }
}
