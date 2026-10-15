#include "game.h"

/* Releases the assets of a list: a count word, then entries of 140 bytes, each led by a command word. The asset
 * word of an entry is at +0x70. A command with no entry of its own (any other value) consumes only its word. */
static void release_texture_if_set(u32 texture)
{
    if (texture != 0) {
        Texture_Release((SpriteTexture *)(uintptr_t)texture);
    }
}

void AssetList_Release(const u32 *list)
{
    const u32 entry_size = 140;
    s32 remaining;
    const u8 *cursor;
    u32 cmd;

    remaining = (s32)list[0];
    cursor = (const u8 *)(list + 1);
    while (remaining > 0) {
        cmd = *(const u32 *)cursor;
        cursor += 4;
        if (cmd == 1) {
            Texture_Release((SpriteTexture *)(uintptr_t)*(const u32 *)(cursor + 0x70));
            cursor += entry_size;
        } else if (cmd == 2) {
            Model_Release((Mesh **)(uintptr_t)(cursor + 0x70));
            cursor += entry_size;
        } else if (cmd == 4) {
            /* The texture is in the entry after this command's own entry. */
            cursor += entry_size;
            release_texture_if_set(*(const u32 *)(cursor + 0x70));
            cursor += entry_size;
        } else if (cmd == 5) {
            release_texture_if_set(*(const u32 *)(cursor + 0x70));
            cursor += entry_size;
        }
        remaining--;
    }
}
