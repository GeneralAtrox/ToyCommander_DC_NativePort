#include "game.h"

/* Reads a float setting; returns CONFIG_FLOAT_DEFAULT (-1.0f) when the key is absent. */
f32 Config_GetFloatOrMinus1(const char *key)
{
    return Config_GetFloat(key, CONFIG_FLOAT_DEFAULT);
}
