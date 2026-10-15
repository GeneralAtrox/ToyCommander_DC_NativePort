#include "game.h"

/* Each block of an entry is 140 bytes (35 words) and holds a slot word at +0x70 (word 28). */

static void release_texture(u32 texture)
{
    Texture_Release((SpriteTexture *)(uintptr_t)texture);
}

static void release_texture_if_set(const u32 *block)
{
    u32 texture = block[28];

    if (texture != 0u) {
        release_texture(texture);
    }
}

static void release_mesh_slot(const u32 *block)
{
    Model_Release((Mesh **)(uintptr_t)&block[28]);
}

/* Releases the assets of the first max entries of a list. The list starts with its entry count. Each entry is a
 * kind word followed by 140-byte blocks; the kind says which block slots hold assets: 1 a texture; 2 a mesh, then
 * a texture two blocks on; 4 a texture one block on; 5 a texture. Other kinds take no blocks. */
void AssetList_ReleaseN(s32 max, const u32 *list)
{
    s32 count;
    s32 list_count;
    const u32 *entry;

    list_count = (s32)list[0];
    count = max;
    if (count > list_count) {
        count = list_count;
    }
    entry = list + 1;
    while (count > 0) {
        u32 kind = entry[0];
        const u32 *block = entry + 1;

        if (kind == 1u) {
            release_texture(block[28]);
            entry = block + 35;
        } else if (kind == 2u) {
            const u32 *texture_block = block + 70;

            release_mesh_slot(block);
            release_texture_if_set(texture_block);
            entry = texture_block + 35;
        } else if (kind == 4u) {
            release_texture_if_set(block + 35);
            entry = block + 70;
        } else if (kind == 5u) {
            release_texture_if_set(block);
            entry = block + 35;
        } else {
            entry = block;
        }
        count -= 1;
    }
}
