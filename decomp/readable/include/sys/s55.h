/* S55: TA vertex list selection, polygon headers and modifier volumes.
 * r14 is the TA write address of the list being written (sh4_r(14) / sh4_set_r(14)); S05's g_curListPtr points
 * at the g_listPtrs field (PvrListPtrs) it belongs to. Lib_VtxListSelect* save r14 into *g_curListPtr, load the
 * chosen list's address into r14 and point g_curListPtr at that field. Lib_PolyHeaderEmit writes a
 * PvrPolyHeader (s18_sprite.h) at r14 (a texture's TSP size bits and TCW when PVR_PCW_TEXTURE is set) and moves
 * r14 on by LIB_TA_BLOCK_BYTES. */
#ifndef S55_H
#define S55_H

#define LIB_TA_BLOCK_BYTES 0x20       /* one TA parameter block */
#define LIB_PVR_TSP_SIZE_MASK 0x3fu   /* TSP U/V size bits, replaced by SpriteTexture.tsp_size */

/* Modifier volumes (g_libModVolHeader). Lib_ModVolBegin selects the opaque modifier list and writes the header
 * there (LAST and the ISP volume mode cleared). When the translucent modifier list is in use (g_listPtrs.trans_mod)
 * it then selects that list, writes the header with PVR_PCW_LIST_TRANSLUCENT added and keeps the address after it
 * in g_libModVolTransStart: the volume's triangles go there. Lib_ModVolEnd moves the last two triangles up one
 * block and writes the header before them as the last polygon (LIB_MODVOL_PCW_LAST, LIB_MODVOL_ISP_INSIDE_LAST);
 * with the translucent list in use it then copies the volume into the opaque modifier list too (the body, the
 * header with the translucent bit cleared, the last two triangles). */
#define LIB_MODVOL_PCW_LAST 0x40u               /* PCW: the volume's last polygon */
#define LIB_MODVOL_ISP_MODE_MASK 0xe0000000u    /* ISP: volume instruction (bits 29-31) */
#define LIB_MODVOL_ISP_INSIDE_LAST 0x20000000u
#define LIB_MODVOL_TAIL_BLOCKS 3                /* blocks Lib_ModVolEnd does not copy from the list */

#endif
