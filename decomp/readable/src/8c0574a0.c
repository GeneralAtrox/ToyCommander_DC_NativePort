#include "game.h"

/* Begins a render pass: the vertex buffer's list starts become the TA list pointers (the modifier lists only
 * when the display configuration has them), then the clip rectangle is set for the pass. */
void Pvr_BeginPass(void)
{
    DisplayConfig *config;

    kmBeginPass(&g_vertexBuffer);
    g_inPass = 1;

    g_listPtrs.translucent = VB_LIST_START(&g_vertexBuffer, PVR_PASS_LIST_TRANSLUCENT) ^ PVR_ADDR_XOR;
    g_listPtrs.opaque = VB_LIST_START(&g_vertexBuffer, PVR_PASS_LIST_OPAQUE) ^ PVR_ADDR_XOR;
    g_listPtrs.punch_through = VB_LIST_START(&g_vertexBuffer, PVR_PASS_LIST_PUNCH) ^ PVR_ADDR_XOR;

    config = g_displayConfig;
    if (config->opaque_mod_list_size != 0) {
        g_listPtrs.opaque_mod = VB_LIST_START(&g_vertexBuffer, PVR_PASS_LIST_OPAQUE_MOD) ^ PVR_ADDR_XOR;
    }
    if (config->trans_mod_list_size != 0) {
        g_listPtrs.trans_mod = VB_LIST_START(&g_vertexBuffer, PVR_PASS_LIST_TRANS_MOD) ^ PVR_ADDR_XOR;
    }

    sh4_set_r(14, g_listPtrs.opaque);
    g_curListPtr = &g_listPtrs.opaque;

    Pvr_SetClipRect(0, 0, 0x280, 0x1e0);
}
