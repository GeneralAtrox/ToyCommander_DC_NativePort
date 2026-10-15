#include "game.h"

/* Looks up the first host file matching spec and fills out with its attributes, size and name.
 * Returns the host handle, or -1 when nothing matches (out is then left alone). */
s32 Fs_FindFirst(const char *spec, FindData *out)
{
    LibHostFindData found;
    s32 handle;

    Mem_Zero(&found, sizeof(found));
    handle = Lib_HostFindFirst(spec, &found);
    if (handle == -1) {
        return handle;
    }

    out->attrib = found.attrib;
    out->size = found.size;
    Shc_StrCpyUnaligned(out->name, found.name, found.size);
    return handle;
}
