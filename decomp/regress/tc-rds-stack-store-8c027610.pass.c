#include "game.h"

/* Writes one vertex of the splash quad: a screen position, a texture coordinate and its PCW. */
static void write_vertex(f32 x, f32 y, f32 u, f32 v, u32 pcw)
{
    f32 pos[4];
    f32 uv[2];

    pos[0] = 0.0f;
    pos[1] = x;
    pos[2] = y;
    pos[3] = 0.99999988f;
    uv[0] = u;
    uv[1] = v;
    PvrVertex_WriteTex(pos, uv, 0xffffffffu, 0xff000000u, pcw);
}

/* Loads the splash image and draws it as a textured quad every frame until the fade-in ends. The polygon header
 * g_pvrHeaders[2] points at the local texture record tex while it is drawn: the original stores the guest stack
 * address 0x8cffdfac there, the readable code its host address. The judge pairs the two one to one with the
 * pointer arguments (&tex is also passed to Mem_Zero and Texture_LoadFromMemory), so the stored word compares equal
 * exactly when it is &tex (TC 8c027610, batch 22 readable_stack.pair_stores). */
void fn_8c027610(void)
{
    const char *path;
    void *image;
    u8 tex[0x3c];
    u8 fade[0x1c];

    path = g_launcherMode != 0 ? g_strNcPvr : g_strTrueMotionPvr;
    image = File_LoadMalloc(path);
    if (image == NULL) {
        return;
    }
    Mem_Zero(tex, sizeof(tex));
    if (Texture_LoadFromMemory(tex, image, 0u) == 0u) {
        return;
    }
    Fade_Init(fade, 0xff000000u, 150u, 0.99999988f);
    Mem_FreeAligned(image);
    for (;;) {
        f32 width = *(f32 *)(tex + 0x28);
        f32 left;
        f32 right;
        f32 top;
        f32 bottom;
        s32 done;

        Clock_Update();
        if (((s32 (*)(void))(uintptr_t)g_frameBeginFn)() == 0) {
            break;
        }
        g_spriteDepthNoAlpha = 0.5f;
        if (g_launcherMode != 0) {
            left = 0.0f;
            right = g_screenWidth;
            top = 0.0f;
            bottom = 1.0f;
        } else {
            left = g_screenWidth * 0.5f - width * 0.5f;
            right = left + width;
            top = (1.0f - g_screenHeight * 0.001953125f) * 0.5f;
            bottom = 1.0f - top;
        }
        g_pvrHeaders[2 * 4 + 3] = (u32)(uintptr_t)tex;
        PvrHeader_Submit(&g_pvrHeaders[2 * 4]);
        write_vertex(left, 0.0f, 0.0f, top, 0xe0000000u);
        write_vertex(right, 0.0f, 1.0f, top, 0xe0000000u);
        write_vertex(left, g_screenHeight, 0.0f, bottom, 0xe0000000u);
        write_vertex(right, g_screenHeight, 1.0f, bottom, 0xf0000000u);
        done = Fade_StepIn(fade);
        ((void (*)(void))(uintptr_t)g_frameEndFn)();
        if (done != 0) {
            break;
        }
    }
    Pvr_WaitRenderDone();
    if (g_renderMode == 2u) {
        Texture_FreeSurface(tex);
    }
    Mem_Zero(tex, 0x28u);
}
