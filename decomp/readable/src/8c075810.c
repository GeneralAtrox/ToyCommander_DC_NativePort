#include "game.h"

/* Emits one 64-byte textured, floating-colour TA vertex at r14 (pos, uv, base ARGB, offset ARGB) and advances
 * r14 past it. The two words after uv are left unwritten. */
void Lib_VtxEmitTexF(const LibClipPos *pos, const LibClipTexAttr *attr, f32 offsetAlpha)
{
    u32 addr;
    u32 *words;
    f32 *floats;
    f32 offsetR = attr->offset_rgb[0];
    f32 offsetG = attr->offset_rgb[1];
    f32 offsetB = attr->offset_rgb[2];
    f32 baseR = attr->base_rgb[0];
    f32 baseG = attr->base_rgb[1];
    f32 baseB = attr->base_rgb[2];
    f32 u = attr->uv[0];
    f32 v = attr->uv[1];
    f32 alpha = attr->alpha;
    u32 xBits = *(const u32 *)&pos->x;
    f32 y = pos->y;
    f32 invW = pos->inv_w;

    addr = sh4_r(14);
    sh4_set_r(14, addr + 2 * PVR_VERTEX_SIZE);
    words = (u32 *)(uintptr_t)addr;
    floats = (f32 *)(uintptr_t)addr;

    sh4_fschg();
    floats[14] = offsetG;
    floats[15] = offsetB;
    floats[12] = offsetAlpha;
    floats[13] = offsetR;
    floats[10] = baseG;
    floats[11] = baseB;
    floats[8] = alpha;
    floats[9] = baseR;
    floats[4] = u;
    floats[5] = v;
    floats[2] = y;
    floats[3] = invW;
    sh4_fschg();
    words[1] = xBits;
    words[0] = PVR_PCW_VERTEX;

    /* In the store queue, the unwritten words 6 and 7 keep what the block sent 0x40 bytes earlier held. */
    if (addr >= 0xe0000000u && addr < 0xe4000000u) {
        const u32 *previous = words - 16;
        words[6] = previous[6];
        words[7] = previous[7];
    }

    /* the loaded values stay in the FPU registers */
    sh4_set_fr(0, alpha);
    sh4_set_fr(1, baseR);
    sh4_set_fr(2, baseG);
    sh4_set_fr(3, baseB);
    sh4_set_fr(5, offsetR);
    sh4_set_fr(6, offsetG);
    sh4_set_fr(7, offsetB);
    sh4_set_fr(8, y);
    sh4_set_fr(9, invW);
    sh4_set_fr(10, u);
    sh4_set_fr(11, v);
}
