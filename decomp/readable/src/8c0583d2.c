#include "game.h"

/* Writes one vertex as a 32-byte block at the store-queue pointer (r14), then advances r14 by 0x20.
 * Block words, low to high: header 0xe0000000, x, y, z, u, v, base colour, offset colour.
 * The words are copied as bits, so the float fields are never converted. */
void PvrVertex_WriteTexAttr(const TaVertexPos *v, const PvrTexAttr *attr)
{
    u32 queueBase = sh4_r(14);
    u32 *block = (u32 *)(uintptr_t)queueBase;
    const u32 *attrWords = (const u32 *)attr;
    const u32 *posWords = (const u32 *)&v->pos;
    u32 offsetArgb;
    u32 baseArgb;
    u32 texU;
    u32 texV;
    u32 posX;
    u32 posY;
    u32 posZ;

    offsetArgb = attrWords[0];
    block[7] = offsetArgb;
    baseArgb = attrWords[1];
    block[6] = baseArgb;
    texU = attrWords[2];
    texV = attrWords[3];
    block[5] = texV;
    block[4] = texU;
    posX = posWords[0];
    posY = posWords[1];
    posZ = posWords[2];
    block[3] = posZ;
    block[2] = posY;
    block[1] = posX;
    block[0] = 0xe0000000u;

    sh4_set_r(14, queueBase + 0x20);
}
