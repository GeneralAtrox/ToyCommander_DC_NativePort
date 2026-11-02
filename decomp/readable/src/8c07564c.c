#include "game.h"

/* Writes a polygon header at dst (the TSP size bits and TCW of its texture when it has one); returns the bytes
 * written. */
static u32 ModVol_WriteHeader(u32 *dst, const PvrPolyHeader *header)
{
    u32 pcw = header->pcw;
    u32 tsp = header->tsp;

    dst[0] = pcw;
    dst[1] = header->isp;
    if ((pcw & PVR_PCW_TEXTURE) == 0) {
        dst[2] = tsp;
        return 12;
    }
    dst[2] = (tsp & ~LIB_PVR_TSP_SIZE_MASK) | header->texture->tsp_size;
    dst[3] = header->texture->tcw;
    return 16;
}

static u32 ModVol_InStoreQueue(u32 addr)
{
    return addr - 0xe0000000u < 0x04000000u;
}

/* RAM behind a store-queue window address (32-byte block) */
static u8 *ModVol_QueueRam(u32 addr)
{
    return (u8 *)(uintptr_t)((u32)(uintptr_t)&g_libModVolHeader & 0xff000000u | (addr & 0x00ffffe0u));
}

/* The pref that sends the header block at addr through the store queue: the bytes not written come from the
 * block that queue held before (one of the two blocks below the list address at entry). */
static void ModVol_FlushQueue(u32 addr, u32 written, u32 entry_ptr)
{
    u32 block = addr & ~0x1fu;
    u32 first = addr - block;
    u32 last = first + written;
    u32 old_block;
    u8 *to;
    u8 *from;
    u32 i;

    if (!ModVol_InStoreQueue(entry_ptr) || !ModVol_InStoreQueue(addr)) {
        return;
    }
    old_block = (entry_ptr & ~0x1fu) - 0x40u;
    if (((block ^ old_block) & 0x20u) != 0) {
        old_block += 0x20u;
    }
    to = ModVol_QueueRam(block);
    from = ModVol_QueueRam(old_block);
    if (to == from) {
        return;
    }
    for (i = 0; i < 32; i++) {
        if (i < first || i >= last) {
            to[i] = from[i];
        }
    }
}

/* Ends a modifier volume: moves the last two triangles up a block, writes the header before them as the last
 * polygon and, with the translucent modifier list in use, copies the volume into the opaque modifier list. */
void Lib_ModVolEnd(void)
{
    PvrPolyHeader *header = &g_libModVolHeader;
    u32 entry_ptr = sh4_r(14);
    u32 list = entry_ptr;
    u32 written;

    Mem_CopyBlocks32((void *)(uintptr_t)list, (void *)(uintptr_t)(list - LIB_TA_BLOCK_BYTES), 1);
    list = sh4_r(14);
    Mem_CopyBlocks32((void *)(uintptr_t)(list - LIB_TA_BLOCK_BYTES),
                     (void *)(uintptr_t)(list - 2 * LIB_TA_BLOCK_BYTES), 1);
    list = sh4_r(14) - 2 * LIB_TA_BLOCK_BYTES;

    header->pcw |= LIB_MODVOL_PCW_LAST;
    header->isp = (header->isp & ~LIB_MODVOL_ISP_MODE_MASK) | LIB_MODVOL_ISP_INSIDE_LAST;
    ModVol_WriteHeader((u32 *)(uintptr_t)list, header);
    list += 3 * LIB_TA_BLOCK_BYTES;

    if (g_listPtrs.trans_mod != 0) {
        s32 count = (s32)(list - g_libModVolTransStart) / LIB_TA_BLOCK_BYTES - LIB_MODVOL_TAIL_BLOCKS;
        u32 body_bytes;

        /* switch to the opaque modifier list */
        *g_curListPtr = list;
        list = g_listPtrs.opaque_mod;
        g_curListPtr = &g_listPtrs.opaque_mod;
        sh4_set_r(14, list);
        Mem_CopyBlocks32((void *)(uintptr_t)list, (void *)(uintptr_t)g_libModVolTransStart, (u32)count);
        list = sh4_r(14);
        body_bytes = (u32)count * LIB_TA_BLOCK_BYTES;
        list += body_bytes;

        header->pcw &= ~PVR_PCW_LIST_TRANSLUCENT;
        written = ModVol_WriteHeader((u32 *)(uintptr_t)list, header);
        ModVol_FlushQueue(list, written, entry_ptr);
        list += LIB_TA_BLOCK_BYTES;
        sh4_set_r(14, list);
        Mem_CopyBlocks32((void *)(uintptr_t)list,
                         (void *)(uintptr_t)(g_libModVolTransStart + body_bytes + LIB_TA_BLOCK_BYTES), 2);
        list = sh4_r(14) + 2 * LIB_TA_BLOCK_BYTES;
    }
    sh4_set_r(14, list);
}
