#include "game.h"

/* Writes the file name for the next screenshot into path. When a new session
   starts, skips over index values whose file already exists, then stops
   searching for good. */
void Screenshot_MakePath(char *path)
{
    if (g_screenshotFindFree != 0) {
        for (;;) {
            sprintf(path, g_strScreenshotNameFmt, g_screenshotIndex);
            if (File_GetSize(path) == 0) {
                break;
            }
            g_screenshotIndex++;
        }
        g_screenshotFindFree = 0;
    }
    sprintf(path, g_strScreenshotNameFmt, g_screenshotIndex);
}
