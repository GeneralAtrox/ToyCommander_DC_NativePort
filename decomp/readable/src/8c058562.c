#include "game.h"

/* Emits one modifier-volume triangle (0x40 bytes) at the TA write pointer r14: the PCW, then the three
 * positions a, b and c, and advances r14 past it. */
void Pvr_EmitModifierTriangle(const TaVertexPos *a, const TaVertexPos *b, const TaVertexPos *c)
{
    u32 frame = sh4_r(14);
    u32 *words = (u32 *)(uintptr_t)frame;
    u32 i;

    sh4_set_r(14, frame + 0x40u);

    *(Vec3 *)&words[7] = c->pos;

    /* The pref sends the second 32-byte block after only words 8 and 9 (c's y and z) were stored: in the
     * store-queue window its other words are the queue's old contents, sent 0x40 bytes earlier. */
    if (((frame + 0x20u) >> 26) == 0x38u) {
        u32 block = (frame + 0x20u) & ~0x1fu;
        u32 *sent = (u32 *)(uintptr_t)block;
        const u32 *old = (const u32 *)(uintptr_t)(block - 0x40u);

        for (i = 0; i < 8; i++) {
            if (block + i * 4u - (frame + 0x20u) >= 8u) {
                sent[i] = old[i];
            }
        }
    }

    *(Vec3 *)&words[4] = b->pos;
    *(Vec3 *)&words[1] = a->pos;
    words[0] = PVR_PCW_VERTEX_END;
}
