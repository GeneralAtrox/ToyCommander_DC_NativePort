#include "game.h"

/* Pops the last element off a LibDynArray used as a stack: copies it into out and drops the count by one.
 * Returns 1 on success, 0 if the array is missing, has no storage or is empty. */
u32 Lib_DynArrayPop(LibDynArray *array, void *out)
{
    void *out_slot;
    s32 elem_size;
    u8 *element;

    out_slot = out;
    if (array == 0) {
        return 0;
    }
    if (array->data == 0) {
        return 0;
    }
    if (array->count <= 0) {
        return 0;
    }

    array->count -= 1;
    elem_size = array->elem_size;

    element = (u8 *)array->data + (u32)array->count * (u32)elem_size;
    Mem_Copy(out, element, (u32)elem_size);

    return 1;
}
