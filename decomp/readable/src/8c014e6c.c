#include "game.h"

/* Starts a sprite header from the template, stores arg4 into its TSP word through the bitfield
 * routine (spec 0xb01), then sets the U/V flip bits from the flip flags and selects culling mode 1. */
void PvrHeader_InitSprite(PvrPolyHeader *header, s32 flip_u, s32 flip_v, u32 arg4)
{
    *header = g_pvrHeaderTemplate;
    header->pcw &= ~PVR_PCW_UV16;

    Shc_BitfieldStore(arg4, 0xb01u, &header->tsp);

    if (flip_u == 0) {
        header->tsp &= ~PVR_TSP_FLIP_U;
    } else {
        header->tsp |= PVR_TSP_FLIP_U;
    }

    if (flip_v == 0) {
        header->tsp &= ~PVR_TSP_FLIP_V;
    } else {
        header->tsp |= PVR_TSP_FLIP_V;
    }

    /* ISP bits 27-28 (culling mode) set to 1 */
    header->isp = (header->isp & ~0x18000000u) | 0x08000000u;
}
