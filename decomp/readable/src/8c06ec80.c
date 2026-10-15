#include "game.h"

/* Appends item to the end of the array. A full array first grows by one element: the storage is reallocated,
 * the old elements are copied over and the old block is freed. Returns 1 if the item was stored, 0 if the array
 * has no storage or the grow failed. */
u32 Lib_DynArrayPush(LibDynArray *array, const void *item)
{
    u32 elem_size;
    u8 *old_data;
    u8 *new_data;

    if (array == NULL) {
        return 0;
    }
    if (array->data == NULL) {
        return 0;
    }

    if (array->count >= array->capacity) {
        old_data = (u8 *)array->data;
        new_data = (u8 *)Mem_AllocAligned((u32)(array->capacity + 1) * (u32)array->elem_size);
        if (new_data == NULL) {
            return 0;
        }

        array->data = new_data;
        Mem_Copy(new_data, old_data, (u32)array->elem_size * (u32)array->capacity);
        array->capacity += 1;
        Mem_FreeAligned(old_data);

        if (array->count >= array->capacity) {
            return 0;
        }
    }

    elem_size = (u32)array->elem_size;
    Mem_Copy((u8 *)array->data + (u32)array->count * elem_size, item, elem_size);
    array->count += 1;
    return 1;
}
