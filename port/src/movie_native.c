/* The opening movies' picture, native: the game still plays each movie itself (Movie_Play: its Duck TrueMotion 2X
 * decoder, its DK4 ADPCM sound through ac_digi, its frame pacing and the START skip in Movie_PollAbort), but each
 * decoded frame goes to the Core's movie picture (port_movie_show_yuv422, runtime/gfx/gfx_movie.c; the movies are
 * named in game.json "media", decoder "game"), converted on the graphics card with the renderer's own YUV sums, in place of the texture upload and the 640x480 textured quad the emulated renderer
 * drew. Every wait, poll and frame hook of Movie_DrawFrame runs as before, on the same blanks; the frees
 * Texture_Upload does run too. --movie-native off keeps the original (the answer key); checks keep it unless
 * --movie-native always. */
#include "game.h"
#include "platform.h"
#include "game_log.h"

static int g_native; /* this movie's picture goes to the kit (asked as it starts) */
static int g_told;   /* this movie's frame-texture count is in the game log */
s32 MovieNative_PollAbort(void); /* below: the skip check this file's frame loop asks too (a wrap covers only the
                                    * translated callers of 8c04c1f0) */

/* 8c04c6f8: the movie, then the kit's picture taken down. */
s32 MovieNative_Play(const char *path)
{
    s32 aborted;
    g_native = port_movie_open(path); /* its clip (game.json "media") in the log; --movie-native decides */
    g_told = 0;
    aborted = Movie_Play(path);
    port_movie_end(aborted != 0); /* the Core video interface hears it played out or skipped */
    if (g_native) port_movie_hide();
    g_native = 0;
    return aborted;
}

/* 8c04c230: Movie_DrawFrame with the picture handed to the kit. */
s32 MovieNative_DrawFrame(MovieHooks *hooks)
{
    u32 pixels;
    SpriteTexture *tex;
    s32 status;
    u32 next_index;
    void *last_image;
    u16 *converted;

    if (!g_native) return Movie_DrawFrame(hooks);
    if (!g_told) { /* Movie_AllocFrames asks for 4 and stops at the first the video memory refuses (the kit's
                    * "texture memory full" line when START skipped the movie before) */
        g_told = 1;
        game_log_line("movie: %d of 4 frame textures, video memory %u in use", (int)g_movieFrameCount,
                      (unsigned)g_textureMemUsed);
    }

    pixels = (u32)Lib_VideoStart(hooks->video);
    for (;;) {
        status = Km_GetTextureStatus(g_movieFrameRenderIds[g_movieFrameIndex]);
        if (status >= PVR_RENDER_DONE_MIN && status <= PVR_RENDER_DONE_MAX) break;
        if (MovieNative_PollAbort() != 0) return 0;
    }

    tex = g_movieFrames[g_movieFrameIndex];
    if (tex != NULL && g_renderMode == RENDER_MODE_PVR) {
        /* Texture_Upload without its kmLoadTexture: the queue wait and the frees it does */
        while (Pvr_TextureQueueBusy() != 0) {
        }
        last_image = g_texLastImage;
        if (last_image != 0) {
            Mem_FreeAligned(last_image);
            g_texLastImage = 0;
        }
        converted = g_texConvertedPixels;
        if (converted != 0) {
            Mem_FreeAligned(converted);
            g_texConvertedPixels = 0;
        }
    }

    tex = g_movieFrames[g_movieFrameIndex];
    while (((s32 (*)(SpriteTexture *))g_frameBeginFn)(tex) == 0) {
        if (MovieNative_PollAbort() != 0) return 0;
    }

    tex = g_movieFrames[g_movieFrameIndex];
    if (tex != NULL) g_pvrHeaders[2].texture = tex; /* what the original leaves the header pointing at */

    do {
        MovieNative_PollAbort();
    } while (Pvr_TextureQueueBusy() != 0);

    /* the picture, for the scene this frame end draws (the quad's scene in the original) */
    if (tex != NULL && g_renderMode == RENDER_MODE_PVR)
        port_movie_show_yuv422((const void *)(uintptr_t)pixels, (u32)tex->width, (u32)tex->height,
                               (u32)tex->width * 2u);

    ((s32 (*)(s32))g_frameEndFn)(1);

    g_movieFrameRenderIds[g_movieFrameIndex] = g_lastRenderId;
    next_index = g_movieFrameIndex + 1;
    g_movieFrameIndex = next_index;
    if ((s32)next_index >= g_movieFrameCount) g_movieFrameIndex = 0;
    return 0;
}

/* 8c04c1f0: Movie_PollAbort, the movies' skip check (START on pad 1, or the exit request), and the Core's skip rule:
 * any button of any pad newly down skips a movie (the user, 2026-11-14), in every run, whoever draws the picture. */
s32 MovieNative_PollAbort(void)
{
    s32 aborted = Movie_PollAbort();
    if (!aborted && port_movie_skip_pressed()) {
        g_movieAborted = 1;
        aborted = 1;
    }
    return aborted;
}
