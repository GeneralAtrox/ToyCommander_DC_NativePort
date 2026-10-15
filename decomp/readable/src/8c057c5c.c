#include "game.h"

/* Moves a list pointer back by 192 bytes when the list is in use. */
static void rewind_list_if_used(u32 *list)
{
    if (*list != 0) {
        *list -= 192;
    }
}

/* Moves a list pointer past block_count 32-byte blocks when the list is in use. */
static void advance_list_if_used(u32 *list, u32 block_count)
{
    if (*list != 0) {
        *list += block_count << 5;
    }
}

/* Copies a recorded list back to its address when the list is in use. */
static void copy_list_blocks(u32 list, u32 src, u32 block_count)
{
    if (list != 0) {
        Mem_CopyBlocks32((void *)(uintptr_t)list, (const void *)(uintptr_t)src, block_count);
    }
}

/* Starts a scene and, when the recorded lists still have replays left, copies them again and
 * advances the list pointers past them. Returns 0 when the scene did not start. */
s32 Pvr_BeginSceneReplay(void)
{
    PvrListRecord *record = &g_listRecord;
    PvrListPtrs *lists = &g_listPtrs;

    if (Pvr_BeginScene() == 0) {
        return 0;
    }

    *g_curListPtr = sh4_r(14);

    rewind_list_if_used(&lists->opaque);
    rewind_list_if_used(&lists->translucent);
    rewind_list_if_used(&lists->punch_through);
    rewind_list_if_used(&lists->opaque_mod);
    rewind_list_if_used(&lists->trans_mod);

    if (record->replays_left != 0 && record->start.opaque != lists->opaque) {
        copy_list_blocks(lists->opaque, record->start.opaque, record->blocks.opaque);
        copy_list_blocks(lists->translucent, record->start.translucent, record->blocks.translucent);
        copy_list_blocks(lists->punch_through, record->start.punch_through, record->blocks.punch_through);
        copy_list_blocks(lists->opaque_mod, record->start.opaque_mod, record->blocks.opaque_mod);
        copy_list_blocks(lists->trans_mod, record->start.trans_mod, record->blocks.trans_mod);
        record->replays_left -= 1;
    }

    advance_list_if_used(&lists->opaque, record->blocks.opaque);
    advance_list_if_used(&lists->translucent, record->blocks.translucent);
    advance_list_if_used(&lists->punch_through, record->blocks.punch_through);
    advance_list_if_used(&lists->opaque_mod, record->blocks.opaque_mod);
    advance_list_if_used(&lists->trans_mod, record->blocks.trans_mod);

    sh4_set_r(14, lists->opaque);
    g_curListPtr = &lists->opaque;
    return 1;
}
