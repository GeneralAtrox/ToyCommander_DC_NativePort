#include "game.h"

/* Returns the default value; the key is not consulted. */
f32 Config_GetFloat(const char *key, f32 def)
{
    (void)key;
    return def;
}
