#include "game.h"

/* Loads frame 0 of the animated HUD texture and copies its image words into g_hudAnimFrame0. */
void Hud_LoadAnimTexture(void)
{
    SpriteTexture *tex;

    tex = Texture_Get(TEXTURE_ID_HUD_ANIM);
    g_hudAnimTexture = tex;
    if (!tex) {
        return;
    }
    g_hudAnimFrame0.image = TEXTURE_IMAGE(tex);
    g_hudAnimFrame0.image_24 = TEXTURE_IMAGE_24(tex);
}
