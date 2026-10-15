#include "game.h"

/* Config stub: the PC registry is gone, so every string getter returns the empty g_configValue. */
const char *Config_GetString2(const char *key)
{
    (void)key;
    return g_configValue;
}
