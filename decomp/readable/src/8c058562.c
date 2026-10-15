#include "game.h"

/* Copies the three vertex positions into the block at the caller's r14, after a tag word, and moves r14 past it. */
void Pvr_EmitModifierTriangle(const TaVertexPos *a, const TaVertexPos *b, const TaVertexPos *c)
{
    u32 block_addr = sh4_r(14);
    u32 *block = (u32 *)(uintptr_t)block_addr;
    Vec3 *a_dst = (Vec3 *)(block + 1);
    Vec3 *b_dst = (Vec3 *)(block + 4);
    Vec3 *c_dst = (Vec3 *)(block + 7);

    sh4_set_r(14, block_addr + 0x40);

    *c_dst = c->pos;
    *b_dst = b->pos;
    *a_dst = a->pos;
    block[0] = 0xf0000000u;
}
