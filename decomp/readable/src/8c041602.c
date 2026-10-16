#include "game.h"

/* Loads the system texture pack once. A stored pack is used where it lies; a packed one is expanded to the free
 * end of the resource buffer first. Then every texture of the pack is uploaded. */
u32 Ghq_InitSysTextures(void)
{
    u8 *base;
    u32 region;
    u32 *offsets;
    SpriteTexture *textures;
    s32 count;
    s32 i;
    char message[0x100];

    /* Kept as the default base: raw.c leaves r13 as the caller set it when no pack is used. */
    base = (u8 *)(uintptr_t)sh4_r(13);
    if (g_sysTexturesLoaded != 0u) {
        return 1u;
    }

    if (g_sysTexPackData != NULL) {
        if (g_sysTexPackHeader.mode == HQR_MODE_STORED) {
            base = g_sysTexPackData;
        } else if (g_sysTexPackHeader.mode == HQR_MODE_LZ_SHORT
                   || g_sysTexPackHeader.mode == HQR_MODE_LZ_LONG) {
            region = ((u32)(uintptr_t)g_resBufEnd - g_sysTexPackHeader.size - 1u) & 0xffffffe0u;
            if (region < (u32)(uintptr_t)g_sysTexPackEnd) {
                Debug_Fatalf(g_strRessGhqSource, 0x2b8, g_strResBufSysTexRes);
            }
            Hqr_Expand((u8 *)(uintptr_t)region, g_sysTexPackData, (s32)g_sysTexPackHeader.size,
                       (s32)g_sysTexPackHeader.mode + 1);
            base = (u8 *)(uintptr_t)region;
        }
    }

    /* The offset table follows the pack's first word. */
    offsets = (u32 *)(base + 4);
    count = g_sysTextureCount;
    textures = g_sysTextures;
    Mem_Zero(textures, (u32)count * sizeof(SpriteTexture));

    for (i = 0; i < count; i++) {
        if (Texture_LoadFromMemory(&textures[i], base + offsets[i], 0u) == 0u) {
            sprintf(message, g_strErrLoadSysTexture, g_fileErrorText);
            Debug_Alert(g_errorStream, message, 0u, 0);
        }
    }

    g_sysTexturesLoaded = 1u;
    return 1u;
}
