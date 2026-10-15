#include "game.h"

/* Copies a control preset's bindings into the player's map and assigns the map to joy. */
void InputMap_ApplyPreset(InputMap *map, s32 joy, s32 preset)
{
    const InputPreset *source = &g_inputPresets[preset];

    g_inputPresetKind = source->kind;
    Mem_Copy(map->bindings, source->bindings, source->size);
    InputMap_SetJoy(map, joy);
}
