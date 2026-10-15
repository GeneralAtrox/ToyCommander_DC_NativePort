#include "game.h"

/* Copies float values from src to dst, count of them. */
static void copy_f32s(f32 *dst, const f32 *src, s32 count)
{
    s32 i;

    for (i = 0; i < count; i++) {
        dst[i] = src[i];
    }
}

/* Appends one textured strip vertex to g_clipTexStrip (position, colours, uv, alpha) in the newest slot,
 * updates the behind-plane mask, and switches the strip handler to Lib_ClipStripTexVertex3. */
void Lib_ClipStripTexVertex2(const f32 *pos4, const f32 *uv, const f32 *baseRgb, const f32 *offsetRgb, f32 alpha)
{
    LibClipPos *newest_pos;
    LibClipTexAttr *newest_attr;
    u32 behind_mask;

    g_clipTexStrip.parity = 1u;

    newest_pos = g_clipTexStrip.pos[2];
    *newest_pos = *(const LibClipPos *)pos4;

    newest_attr = g_clipTexStrip.attrs[2];
    copy_f32s(newest_attr->offset_rgb, offsetRgb, 3);
    copy_f32s(newest_attr->base_rgb, baseRgb, 3);
    copy_f32s(newest_attr->uv, uv, 2);
    newest_attr->alpha = alpha;

    /* The mask shifts down one slot; the newest vertex is behind the plane when inv_w's sign bit is set. */
    behind_mask = g_clipTexStrip.behind_mask >> 1;
    if (*(const s32 *)&newest_pos->inv_w < 0) {
        behind_mask |= LIB_CLIP_BEHIND_NEWEST;
    }
    g_clipTexStrip.behind_mask = behind_mask;

    g_clipVertexTexFn = Lib_ClipStripTexVertex3;
}
