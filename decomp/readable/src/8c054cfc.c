#include "game.h"

/* Makes head the current strip head: copies it into g_curStripHead.
 * Returns 0 and copies nothing when head is missing or has no texture. */
s32 StripHead_SetCurrent(const StripHead *head)
{
    if (head == 0) {
        return 0;
    }
    if (head->texture == 0) {
        return 0;
    }

    Mem_Copy(&g_curStripHead, head, sizeof(StripHead));
    return 1;
}
