#include "game.h"

/* Front-end kind handler: hands the entity straight to FrontEnd_Update. */
void FrontEnd_KindFn(Entity *e)
{
    FrontEnd_Update(e);
}
