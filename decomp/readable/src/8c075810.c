#include "game.h"

/* Writes one 0x40-byte textured vertex with float colours at the vertex stream (r14) and advances the stream
 * past it. The position's x is copied as its raw bits. */
void Lib_VtxEmitTexF(const LibClipPos *pos, const LibClipTexAttr *attr, f32 offsetAlpha)
{
    u32 vertexAddr;
    u8 *vertex;
    u32 xBits;
    f32 y;
    f32 invW;
    f32 texU;
    f32 texV;
    f32 baseAlpha;
    f32 baseR;
    f32 baseG;
    f32 baseB;
    f32 offsetR;
    f32 offsetG;
    f32 offsetB;

    vertexAddr = sh4_r(14);
    sh4_set_r(14, vertexAddr + 0x40u);
    vertex = (u8 *)(uintptr_t)vertexAddr;

    xBits = *(const u32 *)&pos->x;
    y = pos->y;
    invW = pos->inv_w;

    texU = attr->uv[0];
    texV = attr->uv[1];
    baseAlpha = attr->alpha;
    baseR = attr->base_rgb[0];
    baseG = attr->base_rgb[1];
    baseB = attr->base_rgb[2];
    offsetR = attr->offset_rgb[0];
    offsetG = attr->offset_rgb[1];
    offsetB = attr->offset_rgb[2];

    sh4_fschg();

    *(f32 *)(vertex + 0x20) = baseAlpha;
    *(f32 *)(vertex + 0x24) = baseR;
    *(f32 *)(vertex + 0x28) = baseG;
    *(f32 *)(vertex + 0x2c) = baseB;
    *(f32 *)(vertex + 0x30) = offsetAlpha;
    *(f32 *)(vertex + 0x34) = offsetR;
    *(f32 *)(vertex + 0x38) = offsetG;
    *(f32 *)(vertex + 0x3c) = offsetB;

    *(f32 *)(vertex + 0x08) = y;
    *(f32 *)(vertex + 0x0c) = invW;
    *(f32 *)(vertex + 0x10) = texU;
    *(f32 *)(vertex + 0x14) = texV;

    sh4_fschg();

    *(u32 *)(vertex + 0x04) = xBits;
    *(u32 *)(vertex + 0x00) = PVR_PCW_VERTEX;

    sh4_set_fr(0, baseAlpha);
    sh4_set_fr(1, baseR);
    sh4_set_fr(2, baseG);
    sh4_set_fr(3, baseB);
    sh4_set_fr(5, offsetR);
    sh4_set_fr(6, offsetG);
    sh4_set_fr(7, offsetB);
    sh4_set_fr(8, y);
    sh4_set_fr(9, invW);
    sh4_set_fr(10, texU);
    sh4_set_fr(11, texV);
}
