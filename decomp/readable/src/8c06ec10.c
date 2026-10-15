#include "game.h"

/* Sets up an empty dynamic array with room for capacity elements of elemSize bytes.
 * Returns 1 if the element storage was allocated, 0 otherwise. */
u32 Lib_DynArrayInit(LibDynArray *array, s32 elemSize, s32 capacity)
{
    void *data;

    if (array == NULL) {
        return 0;
    }

    array->count = 0;
    data = Mem_AllocAligned((u32)elemSize * (u32)capacity);
    array->data = data;

    if (data != NULL) {
        array->elem_size = elemSize;
        array->capacity = capacity;
        return 1;
    }

    array->elem_size = 0;
    array->capacity = 0;
    return 0;
}
