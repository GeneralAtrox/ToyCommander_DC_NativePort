#include "game.h"

/* Writes a polygon header to the TA list at r14: pcw, isp and tsp, plus the texture's TCW when the polygon is
 * textured (the texture's TSP size bits replace the low bits of tsp). Then r14 moves on by one parameter block. */
void Lib_PolyHeaderEmit(const PvrPolyHeader *header)
{
    u32 ta_addr = sh4_r(14);
    u32 *ta = (u32 *)(uintptr_t)ta_addr;
    u32 pcw = header->pcw;
    u32 tsp;

    ta[0] = pcw;
    ta[1] = header->isp;
    tsp = header->tsp;
    if ((pcw & PVR_PCW_TEXTURE) == 0) {
        ta[2] = tsp;
    } else {
        const SpriteTexture *texture = header->texture;

        ta[2] = (tsp & ~LIB_PVR_TSP_SIZE_MASK) | texture->tsp_size;
        ta[3] = texture->tcw;
    }
    sh4_set_r(14, ta_addr + LIB_TA_BLOCK_BYTES);
}
