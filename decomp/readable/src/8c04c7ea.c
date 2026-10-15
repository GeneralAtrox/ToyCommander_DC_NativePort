#include "game.h"

/* Does nothing with key or value and always reports success (0), matching the original. */
s32 Config_SetString(const char *key, const char *value)
{
    (void)key;
    (void)value;
    return 0;
}
