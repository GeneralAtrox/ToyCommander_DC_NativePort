#include "game.h"

/* Reads the map's bindings into its held bits, and sets pressed and released to the bits that changed. */
u32 InputMap_Update(InputMap *map)
{
    u32 previous_held;
    u32 held;
    u32 changed;

    if (map == NULL) {
        return 0;
    }
    previous_held = map->held;
    held = Input_ReadBindings(map->bindings, map->count);
    changed = held ^ previous_held;
    map->held = held;
    map->pressed = held & changed;
    map->released = previous_held & changed;
    return held;
}
