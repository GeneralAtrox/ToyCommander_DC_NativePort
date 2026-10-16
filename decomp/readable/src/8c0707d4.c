#include "game.h"

/* Copies count floats, moving their bits unchanged. */
static void CopyFloats(f32 *dst, const f32 *src, u32 count)
{
    u32 i;

    for (i = 0; i < count; i++) {
        dst[i] = src[i];
    }
}

/* Stores one strip vertex for the clip routine. The position goes to the second position slot; the offset colour,
 * base colour, uv and alpha go to the second vertex record. Clip flag bit 2 is set when the position's w is negative. */
void Lib_ClipStripVertexTex(const f32 *pos4, const f32 *uv, const f32 *baseRgb, const f32 *offsetRgb, f32 alpha)
{
    u8 *tables = (u8 *)g_hostStdStreamOpen;
    u32 *recordPtrs = (u32 *)(tables + 0xf0);   /* three pointers to 0x24-byte records */
    u32 *posPtrs = (u32 *)(tables + 0x12c);     /* three pointers to 0x10-byte position slots */
    u32 *clipFlags = (u32 *)(tables + 0x138);
    f32 *position;
    f32 *record;
    u32 flags;

    *clipFlags = 0;

    recordPtrs[0] = (u32)(uintptr_t)(tables + 0x84);
    recordPtrs[1] = recordPtrs[0] + 0x24;
    recordPtrs[2] = recordPtrs[1] + 0x24;
    posPtrs[0] = (u32)(uintptr_t)(tables + 0xfc);
    posPtrs[1] = posPtrs[0] + 0x10;
    posPtrs[2] = posPtrs[1] + 0x10;

    position = (f32 *)(uintptr_t)posPtrs[1];
    CopyFloats(position, pos4, 4);

    /* record: offset colour (0), base colour (3), uv (6), alpha (8) */
    record = (f32 *)(uintptr_t)recordPtrs[1];
    CopyFloats(record, offsetRgb, 3);
    CopyFloats(record + 3, baseRgb, 3);
    CopyFloats(record + 6, uv, 2);
    record[8] = alpha;

    flags = *clipFlags >> 1;
    if (((const s32 *)position)[3] < 0) {
        flags |= 4u;
    }
    *clipFlags = flags;

    g_clipVertexTexFn = (ClipVertexTexFn)Lib_ClipStripTexVertex2;
}
