#include "game.h"

/* Sets up the file system: allocates its work area, directory buffer and read buffer, initialises gdFs
 * (retrying while the drive is busy, one vsync per retry) and registers the error handler. */
void Fs_Init(void)
{
    s32 retries;
    s32 status;

    g_fsWork = Mem_AllocAligned32(FS_WORK_SIZE);
    g_fsDirBuf = Mem_AllocAligned32(FS_DIRREC_SIZE(FS_MAX_DIRENT));
    g_fsDirRec = (FsDirRec *)gdFsCreateDirhn(g_fsDirBuf, FS_MAX_DIRENT);
    if (g_fsWork == NULL || g_fsDirBuf == NULL || g_fsDirRec == NULL) {
        return;
    }

    retries = FS_INIT_RETRIES;
    for (;;) {
        status = gdFsInit(FS_MAX_OPEN, g_fsWork, FS_MAX_DIRENT, g_fsDirBuf);
        if (status == 0) {
            /* the path string sits 0x3c4 bytes into the g_strResBufSounds block */
            DirCache_AddTree((char *)g_strResBufSounds + 0x3c4);
            DirCache_ChangeDir((char *)g_strResBufSounds + 0x3c4);
            g_fsReadBuf = Mem_AllocAligned(FS_READ_BUF_SIZE);
            gdFsEntryErrFuncAll((SdkProc)Fs_OnError, NULL);
            return;
        }
        retries--;
        if (retries <= 0) {
            return;
        }
        Km_WaitVSync();
    }
}
