#include "game.h"

/* Writes a modifier volume header (four words) to the TA block at dst_addr. A textured header takes its TSP size
 * bits and its TCW from the texture; an untextured header writes only three words. */
static void ModVol_WriteHeader(u32 dst_addr, const PvrPolyHeader *src)
{
    u32 *dst;
    u32 pcw;
    u32 tsp;
    const SpriteTexture *texture;

    dst = (u32 *)(uintptr_t)dst_addr;
    pcw = src->pcw;
    dst[0] = pcw;
    dst[1] = src->isp;
    tsp = src->tsp;
    if ((pcw & PVR_PCW_TEXTURE) == 0u) {
        dst[2] = tsp;
        return;
    }
    texture = src->texture;
    dst[2] = (tsp & ~LIB_PVR_TSP_SIZE_MASK) | texture->tsp_size;
    dst[3] = texture->tcw;
}

/* Ends the modifier volume being written at r14: moves its last two triangles up one block and writes the volume
 * header before them as the last polygon. With the translucent modifier list in use, the volume is also copied
 * into the opaque modifier list. */
void Lib_ModVolEnd(void)
{
    PvrPolyHeader *header;
    u32 list_end;
    u32 header_addr;
    u32 volume_end;
    u32 trans_mod;
    u32 trans_start;
    u32 body_blocks;
    u32 body_bytes;
    u32 opaque_start;
    u32 opaque_end;

    header = &g_libModVolHeader;
    list_end = sh4_r(14);

    Mem_CopyBlocks32((void *)(uintptr_t)list_end, (const void *)(uintptr_t)(list_end - 0x20u), 1u);
    Mem_CopyBlocks32((void *)(uintptr_t)(list_end - 0x20u), (const void *)(uintptr_t)(list_end - 0x40u), 1u);

    header_addr = list_end - 0x40u;
    sh4_set_r(14, header_addr);

    header->pcw |= LIB_MODVOL_PCW_LAST;
    header->isp = (header->isp & ~LIB_MODVOL_ISP_MODE_MASK) | LIB_MODVOL_ISP_INSIDE_LAST;
    ModVol_WriteHeader(header_addr, header);

    trans_mod = g_listPtrs.trans_mod;
    volume_end = header_addr + 0x60u;
    sh4_set_r(14, volume_end);
    if (trans_mod == 0u) {
        return;
    }

    /* Blocks of the volume body, from the translucent list start up to the header, excluding the tail blocks. */
    trans_start = g_libModVolTransStart;
    body_blocks = (u32)((s32)(volume_end - trans_start) / 32) - LIB_MODVOL_TAIL_BLOCKS;

    *g_curListPtr = volume_end;
    opaque_start = g_listPtrs.opaque_mod;
    sh4_set_r(14, opaque_start);
    g_curListPtr = &g_listPtrs.opaque_mod;

    trans_start = g_libModVolTransStart;
    Mem_CopyBlocks32((void *)(uintptr_t)opaque_start, (const void *)(uintptr_t)trans_start, body_blocks);

    body_bytes = body_blocks << 5;
    opaque_end = opaque_start + body_bytes;
    sh4_set_r(14, opaque_end);

    header->pcw &= ~PVR_PCW_LIST_TRANSLUCENT;
    ModVol_WriteHeader(opaque_end, header);

    trans_start = g_libModVolTransStart;
    sh4_set_r(14, opaque_end + 0x20u);
    Mem_CopyBlocks32((void *)(uintptr_t)(opaque_end + 0x20u),
                     (const void *)(uintptr_t)(trans_start + body_bytes + 0x20u), 2u);
    sh4_set_r(14, opaque_end + 0x60u);
}
