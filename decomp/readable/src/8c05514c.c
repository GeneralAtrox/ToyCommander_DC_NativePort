#include "game.h"

/* Resets h to the template header, marks it as a textured polygon, and attaches tex when one is given. */
void PvrHeader_InitTextured(PvrPolyHeader *h, SpriteTexture *tex)
{
    *h = g_pvrHeaderTemplate;
    h->pcw |= PVR_PCW_UV16 | PVR_PCW_TEXTURE;
    if (tex != 0) {
        h->texture = tex;
    }
}
