#include "game.h"

/* Sets the joypad number of every binding in the map. The count is compared unsigned, as the original does. */
void InputMap_SetJoy(InputMap *map, s32 joy)
{
    u32 index;

    for (index = 0; index < (u32)map->count; index++) {
        map->bindings[index].joy = joy;
    }
}
