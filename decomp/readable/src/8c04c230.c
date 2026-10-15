#include "game.h"

/* One vertex of the movie quad (depth 0.5). pcw is PVR_PCW_VERTEX, or PVR_PCW_VERTEX_END for the last one. */
static void write_movie_vertex(f32 x, f32 y, f32 u, f32 v, u32 pcw)
{
    TaVertexPos pos;
    Vec2 uv;

    pos.zero = 0.0f;
    pos.pos.x = x;
    pos.pos.y = y;
    pos.pos.z = 0.5f;
    uv.x = u;
    uv.y = v;
    PvrVertex_WriteTex(&pos, &uv, 0xffffffffu, PVR_OFFSET_ARGB_NONE, pcw);
}

/* Draws the next movie frame: waits until its render is done, uploads its pixels, runs the frame begin hook,
 * submits a 640x480 textured quad, waits for the queue, runs the frame end hook and advances the frame index. */
s32 Movie_DrawFrame(MovieHooks *hooks)
{
    u32 pixels;
    SpriteTexture *tex;
    s32 status;
    u32 next_index;

    /* raw.c first zeroes every 0x20th word of the operand cache RAM at 0xf4000000 (0x4000 bytes). That
     * region cannot be written through a typed pointer here (the access faults), so it is not cleared. */
    pixels = (u32)Lib_VideoStart(hooks->video);

    for (;;) {
        status = Km_GetTextureStatus(g_movieFrameRenderIds[g_movieFrameIndex]);
        if (status >= PVR_RENDER_DONE_MIN && status <= PVR_RENDER_DONE_MAX) {
            break;
        }
        if (Movie_PollAbort() != 0) {
            return 0;
        }
    }

    tex = g_movieFrames[g_movieFrameIndex];
    if (tex != NULL && g_renderMode == RENDER_MODE_PVR) {
        Texture_Upload(tex, (const void *)(uintptr_t)pixels);
    }

    tex = g_movieFrames[g_movieFrameIndex];
    while (((s32 (*)(SpriteTexture *))g_frameBeginFn)(tex) == 0) {
        if (Movie_PollAbort() != 0) {
            return 0;
        }
    }

    tex = g_movieFrames[g_movieFrameIndex];
    if (tex != NULL) {
        g_pvrHeaders[2].texture = tex;
        PvrHeader_Submit(&g_pvrHeaders[2]);
    }

    write_movie_vertex(0.0f, 0.0f, 0.0f, 0.0f, PVR_PCW_VERTEX);
    write_movie_vertex(640.0f, 0.0f, g_movieUMax, 0.0f, PVR_PCW_VERTEX);
    write_movie_vertex(0.0f, 480.0f, 0.0f, g_movieVMax, PVR_PCW_VERTEX);
    write_movie_vertex(640.0f, 480.0f, g_movieUMax, g_movieVMax, PVR_PCW_VERTEX_END);

    /* the poll's result is not checked here */
    do {
        Movie_PollAbort();
    } while (Pvr_TextureQueueBusy() != 0);

    ((s32 (*)(s32))g_frameEndFn)(1);

    g_movieFrameRenderIds[g_movieFrameIndex] = g_lastRenderId;
    next_index = g_movieFrameIndex + 1;
    g_movieFrameIndex = next_index;
    if ((s32)next_index >= g_movieFrameCount) {
        g_movieFrameIndex = 0;
    }

    return 0;
}
