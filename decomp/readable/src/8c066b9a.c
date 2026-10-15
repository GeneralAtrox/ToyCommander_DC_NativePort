#include "game.h"

/* Returns the name of pad slot 'index' via the pad name callback, or an empty
   string when no callback is installed or the slot is out of range (0..3). */
const char *Pad_GetName(s32 index)
{
    PadNameFn getName = g_padNameFn;

    if (getName == 0) {
        return g_strNoPadName;
    }
    if (index < 0 || index >= 4) {
        return g_strNoPadName;
    }
    return getName(index);
}
