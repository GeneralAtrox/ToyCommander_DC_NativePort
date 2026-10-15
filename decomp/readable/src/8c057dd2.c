#include "game.h"

/* Puts a list pointer into the word at offset in the vertex buffer's block. The buffer's first word is the block's
 * address (KMVERTEXBUFFDESC is opaque here); the word keeps its top 6 bits. */
static void store_list_ptr(u32 offset, u32 list_ptr)
{
    u32 *word;

    word = (u32 *)((u8 *)(uintptr_t)*(u32 *)&g_vertexBuffer + offset);
    *word = (*word & 0xfc000000u) | (list_ptr & 0x03ffffffu);
}

/* Ends the scene into a texture. With tex == 0 a new texture is made (and freed again if it cannot be created).
 * The vertex lists are linked into the vertex buffer, the frame is submitted and rendered into the texture, and
 * the texture becomes the render target. Returns the texture, or 0 when no frame is open or no texture was made. */
SpriteTexture *Pvr_EndSceneToTexture(SpriteTexture *tex)
{
    DisplayConfig *config;

    /* The frame-open hook takes the texture as its one argument. */
    if (((s32 (*)(SpriteTexture *))g_frameIsOpenFn)(tex) == 0) {
        return 0;
    }

    if (tex == 0) {
        tex = (SpriteTexture *)Mem_AllocAligned(SPRITE_TEXTURE_SIZE);
        if (tex == 0) {
            return 0;
        }
        Mem_Zero(tex, SPRITE_TEXTURE_SIZE);
        if (g_renderMode != RENDER_MODE_PVR
            || Texture_CreateEmpty(tex, 0, 10000, 10000, 0) == 0) {
            Mem_FreeAligned(tex);
            return 0;
        }
        g_renderTextureOwned = 1;
    } else {
        g_renderTextureOwned = 0;
    }

    *g_curListPtr = sh4_r(14);

    store_list_ptr(0x08, g_listPtrs.translucent);
    store_list_ptr(0x00, g_listPtrs.opaque);
    store_list_ptr(0x10, g_listPtrs.punch_through);

    config = g_displayConfig;
    if (config->opaque_mod_list_size != 0) {
        store_list_ptr(0x04, g_listPtrs.opaque_mod);
    }
    if (config->trans_mod_list_size != 0) {
        store_list_ptr(0x0c, g_listPtrs.trans_mod);
    }

    kmEndPass(&g_vertexBuffer);
    g_renderTextureId = Km_RenderToTexture(TEX_SURFACE(tex), 1);
    kmEndScene(&g_kmConfig);

    g_renderTexture = tex;
    return tex;
}
