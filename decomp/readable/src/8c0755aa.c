#include "game.h"

/* Writes one volume header (4 words, or 3 when untextured) to the TA list at dst. */
static void ModVol_WriteHeader(u32 *dst, const PvrPolyHeader *header)
{
    dst[0] = header->pcw;
    dst[1] = header->isp;
    if ((header->pcw & PVR_PCW_TEXTURE) == 0u) {
        dst[2] = header->tsp;
        return;
    }
    dst[2] = (header->tsp & ~LIB_PVR_TSP_SIZE_MASK) | header->texture->tsp_size;
    dst[3] = header->texture->tcw;
}

static void ModVol_SaveWord(u32 *slot, u32 value)
{
    *slot = value;
}

/* Starts a modifier volume: its header goes to the opaque modifier list, and to the translucent one as well when
 * that list is in use (then g_libModVolTransStart is the address after the header). */
void Lib_ModVolBegin(void)
{
    PvrPolyHeader *header = &g_libModVolHeader;
    u32 write_addr;
    u32 saved_r13;
    u32 saved_r12;

    /* The original leaves two words in its own stack frame (the callee-saved registers it was entered with). */
    ModVol_SaveWord(&saved_r13, sh4_r(13));
    ModVol_SaveWord(&saved_r12, sh4_r(12));

    write_addr = sh4_r(14);
    *g_curListPtr = write_addr;
    g_curListPtr = &g_listPtrs.opaque_mod;
    write_addr = g_listPtrs.opaque_mod;

    header->pcw &= ~LIB_MODVOL_PCW_LAST;
    header->isp &= ~LIB_MODVOL_ISP_MODE_MASK;
    ModVol_WriteHeader((u32 *)(uintptr_t)write_addr, header);
    write_addr += LIB_TA_BLOCK_BYTES;

    if (g_listPtrs.trans_mod != 0u) {
        *g_curListPtr = write_addr;
        g_curListPtr = &g_listPtrs.trans_mod;
        write_addr = g_listPtrs.trans_mod;

        header->pcw |= PVR_PCW_LIST_TRANSLUCENT;
        ModVol_WriteHeader((u32 *)(uintptr_t)write_addr, header);
        write_addr += LIB_TA_BLOCK_BYTES;
        g_libModVolTransStart = write_addr;
    }

    sh4_set_r(14, write_addr);
}
