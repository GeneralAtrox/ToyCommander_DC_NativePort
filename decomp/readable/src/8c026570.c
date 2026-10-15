#include "game.h"

/* Rebases a table of pointers: adds the table's own address to each entry. */
void Reloc_Offsets(u32 *table, s32 count)
{
    u32 base = (u32)(uintptr_t)table;
    s32 i;

    for (i = 0; i < count; i++) {
        table[i] += base;
    }
}
