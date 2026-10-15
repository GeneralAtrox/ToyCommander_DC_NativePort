#include "game.h"

/* Stores a TA list address in a vertex buffer word. The top six bits of the word are control bits and are kept. */
static void Pvr_SetListWord(u32 *word, u32 listAddr)
{
    *word = (*word & 0xfc000000u) | (listAddr & 0x03ffffffu);
}

/* Ends the render pass: saves the current list write address, checks for overflow, copies the five list
 * addresses into the vertex buffer (the modifier lists only when the display config has them), then ends the pass. */
void Pvr_EndPass(void)
{
    /* The descriptor's first word points at the block that holds the list addresses. */
    u8 *vertexBuffer = *(u8 **)&g_vertexBuffer;
    DisplayConfig *config = g_displayConfig;

    *g_curListPtr = sh4_r(14);
    Pvr_CheckOverflows();

    Pvr_SetListWord((u32 *)(vertexBuffer + 0x08), g_listPtrs.translucent);
    Pvr_SetListWord((u32 *)(vertexBuffer + 0x00), g_listPtrs.opaque);
    Pvr_SetListWord((u32 *)(vertexBuffer + 0x10), g_listPtrs.punch_through);

    if (config->opaque_mod_list_size != 0u) {
        Pvr_SetListWord((u32 *)(vertexBuffer + 0x04), g_listPtrs.opaque_mod);
    }
    if (config->trans_mod_list_size != 0u) {
        Pvr_SetListWord((u32 *)(vertexBuffer + 0x0c), g_listPtrs.trans_mod);
    }

    kmEndPass(&g_vertexBuffer);
    g_inPass = 0;
}
