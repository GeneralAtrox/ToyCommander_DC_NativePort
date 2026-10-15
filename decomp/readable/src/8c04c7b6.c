#include "game.h"

/* Config stub: the key is ignored and the shared (empty) string buffer is returned. */
const char *Config_GetString(const char *key)
{
    (void)key;
    return g_configValue;
}
