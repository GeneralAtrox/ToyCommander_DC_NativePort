#include "game.h"

/* Applies the currently selected control preset to all inputs. */
void Input_ApplyCurrentPreset(void)
{
    Input_ApplyPresetAll(g_controlPreset);
}
