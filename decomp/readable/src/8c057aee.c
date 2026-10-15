#include "game.h"

/* Size of a list in 32-byte blocks: the distance between its previous and current end, divided by 0x20. */
static u32 list_size_blocks(u32 prev_end, u32 cur_end)
{
    return (u32)Shc_DivS32(0x20, (s32)(prev_end - cur_end));
}

/* Records the five TA lists of the pass just built into g_listRecord: where each one started, how many blocks it
 * used, and the replay count. The list pointers are restored to their previous values afterwards. */
void Pvr_RecordLists(void)
{
    PvrListPtrs prev_lists;
    DisplayConfig *config;
    u8 prev_in_pass;

    prev_in_pass = g_inPass;
    g_inPass = 0;
    *g_curListPtr = sh4_r(14);

    prev_lists = g_listPtrs;
    config = g_displayConfig;

    g_listPtrs.opaque = VB_LIST_START(&g_vertexBuffer, 0) ^ PVR_ADDR_XOR;
    g_listPtrs.translucent = VB_LIST_START(&g_vertexBuffer, 2) ^ PVR_ADDR_XOR;
    g_listPtrs.punch_through = VB_LIST_START(&g_vertexBuffer, 4) ^ PVR_ADDR_XOR;
    if (config->opaque_mod_list_size != 0) {
        g_listPtrs.opaque_mod = VB_LIST_START(&g_vertexBuffer, 1) ^ PVR_ADDR_XOR;
    }
    if (config->trans_mod_list_size != 0) {
        g_listPtrs.trans_mod = VB_LIST_START(&g_vertexBuffer, 3) ^ PVR_ADDR_XOR;
    }

    g_listRecord.start = g_listPtrs;

    g_listRecord.blocks.opaque = list_size_blocks(prev_lists.opaque, g_listPtrs.opaque);
    g_listRecord.blocks.translucent = list_size_blocks(prev_lists.translucent, g_listPtrs.translucent);
    g_listRecord.blocks.punch_through = list_size_blocks(prev_lists.punch_through, g_listPtrs.punch_through);
    g_listRecord.blocks.opaque_mod = list_size_blocks(prev_lists.opaque_mod, g_listPtrs.opaque_mod);
    g_listRecord.blocks.trans_mod = list_size_blocks(prev_lists.trans_mod, g_listPtrs.trans_mod);

    g_listPtrs = prev_lists;
    g_inPass = prev_in_pass;

    g_listRecord.replays_left = config->replay_frames - 1;
}
