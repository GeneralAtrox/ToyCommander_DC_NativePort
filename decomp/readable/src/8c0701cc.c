#include "game.h"

/* The stream block holds the vertex pointer table and two vertices (16 bytes each), one for the
 * position and one for the colour. The table entries point at the block's own vertices. */
static u32 BlockWord(const void *p)
{
    return (u32)(uintptr_t)p;
}

static void CopyFloats(f32 *dst, const f32 *src, u32 count)
{
    u32 i;

    for (i = 0; i < count; i++) {
        dst[i] = src[i];
    }
}

/* Writes one strip vertex's position and colour (rgb plus alpha) into the stream block, records the
 * sign of the position's last word in the flag word, and installs Lib_ClipStripColorVertex2 as the colour writer. */
void Lib_ClipStripVertexColor(const f32 *pos4, const f32 *rgb, f32 alpha)
{
    u8 *block = (u8 *)g_hostStdStreamOpen;
    u32 *leadPtrs = (u32 *)(block + 0x34);
    u32 *tailPtrs = (u32 *)(block + 0x70);
    f32 *colourVertex = (f32 *)(block + 0x14);
    f32 *positionVertex = (f32 *)(block + 0x50);
    u32 *flags = (u32 *)(block + 0x7c);

    leadPtrs[0] = BlockWord(block + 0x04);
    leadPtrs[1] = BlockWord(colourVertex);
    leadPtrs[2] = BlockWord(block + 0x24);
    tailPtrs[0] = BlockWord(block + 0x40);
    tailPtrs[1] = BlockWord(positionVertex);
    tailPtrs[2] = BlockWord(block + 0x60);

    CopyFloats(positionVertex, pos4, 4);
    CopyFloats(colourVertex, rgb, 3);
    colourVertex[3] = alpha;

    *flags = 0;
    if (*(s32 *)&positionVertex[3] < 0) {
        *flags = 4;
    }

    g_clipVertexColorFn = (ClipVertexColorFn)Lib_ClipStripColorVertex2;
}
