#include "game.h"

/* Returns the default value (-1) for an integer config setting. The key is not forwarded. */
s32 Config_GetIntOrMinus1(const char *key)
{
    (void)key;
    return Config_GetInt((const char *)0, CONFIG_INT_DEFAULT);
}
