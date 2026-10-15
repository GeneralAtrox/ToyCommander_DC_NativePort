#include "game.h"

/* Sets the backdrop's polygon header from the template: textured, UVs as 32-bit, no clamping, alpha ignored,
 * and ISP culling mode 1. */
static void Menu_SetBackdropHeader(OverlaySprite *backdrop)
{
    PvrPolyHeader *header = &backdrop->header;

    *header = g_pvrHeaderTemplate;
    header->pcw &= ~PVR_PCW_UV16;
    header->tsp &= ~PVR_TSP_USE_ALPHA;
    header->tsp &= ~PVR_TSP_FLIP_U;
    header->tsp &= ~PVR_TSP_FLIP_V;
    header->tsp &= ~0x00010000u;
    header->tsp &= ~0x00008000u;
    header->isp = (header->isp & 0xe7ffffffu) | 0x08000000u;
    header->pcw |= PVR_PCW_TEXTURE;
    header->texture = backdrop->texture;
    header->tsp |= PVR_TSP_IGNORE_TEX_ALPHA;
}

/* Loads texture_id into the backdrop sprite; the header is only set up when the texture exists. */
static void Menu_BindBackdrop(s32 texture_id)
{
    OverlaySprite *backdrop = &g_menuBackdropSprite;
    SpriteTexture *texture;

    OverlaySprite_Init(backdrop, texture_id);
    texture = Texture_Get((u32)texture_id);
    backdrop->texture = texture;
    if (texture == NULL) {
        return;
    }
    Menu_SetBackdropHeader(backdrop);
}

/* Binds texture_id (when positive) to the menu target that slot names. Slots without a target do nothing. */
void Menu_BindTexture(s32 texture_id, s32 slot)
{
    if (texture_id <= 0) {
        return;
    }

    switch (slot) {
    case 5:
        OverlaySprite_Init(&g_menuPanelSprite, texture_id);
        return;
    case 9:
        OverlaySprite_Init(&g_menuSliderSprite, texture_id);
        return;
    case 10:
    case 11:
    case 12:
    case 13:
        OverlaySprite_Init(&g_menuMarkSprites[slot - 10], texture_id);
        return;
    case 0x35:
        g_levelPlaceholderTexture = Texture_Get((u32)texture_id);
        return;
    case 0x36:
        Menu_BindBackdrop(texture_id);
        return;
    case 0x72:
    case 0x73:
    case 0x74:
    case 0x75:
    case 0x76:
        g_hudIconTextures[slot - 0x72] = Texture_Get((u32)texture_id);
        return;
    case 0x7f:
        OverlaySprite_Init(&g_menuVmuFullSprite, texture_id);
        return;
    case 0x81:
        g_menuTexture81 = Texture_Get((u32)texture_id);
        return;
    case 0x88:
        OverlaySprite_Init(&g_loadingSprite, texture_id);
        return;
    case 0x89:
    case 0x8a:
    case 0x8b:
    case 0x8c:
    case 0x8d:
        OverlaySprite_Init(&g_menuResultSprites[slot - 0x89], texture_id);
        return;
    default:
        return;
    }
}
