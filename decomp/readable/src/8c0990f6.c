#include "game.h"

/* Walks every 0x70-byte slot of the table that *param_1 points to (the slot count is the table's word 0x04, the
 * slots start at 0xd0) and calls Lib_MovieFillStreamRecord on each node of the slot's list (head at slot word 0x5c, the next
 * node at node word 0x08). */
void Lib_TableForEachNode(void *tableRef)
{
    u32 param_1 = (u32)(uintptr_t)tableRef;
    u32 *table_ref = (u32 *)(uintptr_t)param_1;
    u8 *slot = (u8 *)(uintptr_t)*table_ref + 0xd0;
    s32 index;

    for (index = 0; index < *(s32 *)((u8 *)(uintptr_t)*table_ref + 4); index++) {
        u32 node = *(u32 *)(slot + 0x5c);

        while (node != 0) {
            Lib_MovieFillStreamRecord((void *)(uintptr_t)((s32)node));
            node = *(u32 *)((u8 *)(uintptr_t)node + 8);
        }
        slot += 0x70;
    }
}
