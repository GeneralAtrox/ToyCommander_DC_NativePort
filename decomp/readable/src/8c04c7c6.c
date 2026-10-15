#include "game.h"

/* Returns the default value unchanged; the key is not consulted. */
s32 Config_GetInt(const char *key, s32 def)
{
    (void)key;
    return def;
}
