#include "game.h"

/* Sets the default fog (no table, colour from the display configuration), then applies it. */
void Fog_InitDefault(void)
{
    DisplayConfig *config = g_displayConfig;

    Fog_Set(&g_defaultFog, 0, config->fog_color, 0.9999999f, 9.9999994e-08f, 1.0f);
    Fog_ApplyDefault();
}
