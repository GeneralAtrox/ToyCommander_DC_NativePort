#include "game.h"

/* Makes mode the emitter's only mode bit. Returns 1 for a known mode, 0 (emitter unchanged) otherwise. */
s32 Emitter_SetMode(Emitter *em, u32 mode)
{
    if (mode == 8) {
        em->flags = (em->flags | EMITTER_MODE_8) & ~(EMITTER_MODE_2 | EMITTER_MODE_4);
        return 1;
    }
    if (mode == 2) {
        em->flags = (em->flags & ~(EMITTER_MODE_8 | EMITTER_MODE_4)) | EMITTER_MODE_2;
        return 1;
    }
    if (mode == 4) {
        em->flags = (em->flags & ~(EMITTER_MODE_8 | EMITTER_MODE_2)) | EMITTER_MODE_4;
        return 1;
    }
    return 0;
}
