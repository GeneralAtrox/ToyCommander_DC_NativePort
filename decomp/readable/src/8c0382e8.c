#include "game.h"

/* Per-frame callback of the front end hook entity: draws the front-end menu. The entity is not used. */
void FrontEnd_FrameFn(Entity *e)
{
    (void)e;
    /* Menu_DrawFrontEnd reads r14 as runtime state; pass the caller's value on unchanged. */
    sh4_set_r(14, sh4_r(14));
    Menu_DrawFrontEnd();
}
