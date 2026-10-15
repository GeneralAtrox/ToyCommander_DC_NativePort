#include "game.h"

/* Size in bytes of the named entry in the open HQR archive, or 0 if the archive
 * is not open or the name is not found. */
u32 HqrFs_GetFileSize(const char *name)
{
    HqrFsEntry *entries;
    u32 index;

    if (g_hqrFile == 0) {
        return 0;
    }
    index = (u32)HqrFs_FindEntry(name);
    if (index == 0xffffffffu) {
        return 0;
    }
    entries = g_hqrEntries;
    return entries[index].size;
}
