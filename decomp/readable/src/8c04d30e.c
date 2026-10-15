#include "game.h"

/* Gets the next host file in a find sequence. On success, copies its attributes, size and name into out. */
s32 Fs_FindNext(s32 handle, FindData *out)
{
    LibHostFindData found;
    s32 result;

    Mem_Zero(&found, sizeof(found));
    result = Lib_HostFindNext(handle, &found);
    if (result != -1) {
        out->attrib = found.attrib;
        out->size = found.size;
        Shc_StrCpyUnaligned(out->name, found.name, (u32)result);
    }
    return result;
}
