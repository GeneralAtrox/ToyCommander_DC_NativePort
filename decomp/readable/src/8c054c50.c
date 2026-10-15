#include "game.h"

/* Gives the strip head (target, or the current strip head when target is NULL) the texture called name. Without a
 * texture it falls back to a 16 x 16 size. */
s32 StripHead_LoadTexture(const char *name, StripHead *target)
{
    SpriteTexture *texture;
    StripHead *head;

    texture = Texture_Load(name, 1);

    head = target;
    if (head == NULL) {
        head = &g_curStripHead;
    }

    if (texture == NULL) {
        head->texture = NULL;
        head->tex_width = 16.0f;
        head->tex_height = 16.0f;
        return 0;
    }

    Lib_SpriteInit((LibSprite *)head, texture, 0xffffffffu, 0.0f, 0.0f, 1.0f, 1.0f, texture->width, texture->height,
                   0.0f, 0.0f);

    /* ISP: depth compare mode (bits 31..29) set to always. */
    head->isp = (head->isp & 0x1fffffffu) | 0xe0000000u;
    /* TSP: clear bits 13, 14 and 20. */
    head->tsp &= ~(0x00006000u | 0x00100000u);

    /* The shared stack is set up once; a stack that already has its data is left alone. */
    if (g_stripHeadStack.data != NULL) {
        return 1;
    }

    if (Lib_DynArrayInit(&g_stripHeadStack, 0x10, 5) != 0) {
        return 1;
    }
    return 0;
}
