#include "game.h"

/* Moves the animated HUD texture to the frame for the current game time (one frame per 83 ticks, 16 frames).
 * Frame 0 is the saved image; the other frames are the textures of TEXTURE_ID_HUD_ANIM + frame. */
void Hud_UpdateAnimTexture(void)
{
    u32 gameTime;
    f32 ticks;
    s32 frame;
    SpriteTexture *texture;
    SpriteTexture *frameTexture;

    gameTime = g_gameTime;
    /* g_gameTime is unsigned: convert it to float without losing the top bit. */
    ticks = (f32)(s32)gameTime;
    if ((s32)gameTime < 0) {
        ticks = ticks + 4294967296.0f;
    }
    ticks = ticks * 0.012048192f;
    frame = sh4_ftrc(ticks) & (HUD_ANIM_FRAME_COUNT - 1);

    if (frame == g_hudAnimFrame) {
        return;
    }
    g_hudAnimFrame = frame;

    texture = g_hudAnimTexture;
    if (texture == NULL) {
        return;
    }

    if (frame == 0) {
        TEXTURE_IMAGE(texture) = g_hudAnimFrame0.image;
        TEXTURE_IMAGE_24(g_hudAnimTexture) = g_hudAnimFrame0.image_24;
        return;
    }

    frameTexture = Texture_Get(TEXTURE_ID_HUD_ANIM + (u32)frame);
    if (frameTexture == NULL) {
        return;
    }
    TEXTURE_IMAGE(g_hudAnimTexture) = TEXTURE_IMAGE(frameTexture);
    TEXTURE_IMAGE_24(g_hudAnimTexture) = TEXTURE_IMAGE_24(frameTexture);
}
