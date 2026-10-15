#include "game.h"

/* Copies the current strip head into *out. Does nothing when out is NULL. */
void StripHead_GetCurrent(StripHead *out)
{
    if (out == NULL) {
        return;
    }
    Mem_Copy(out, &g_curStripHead, sizeof(StripHead));
}
