#include "game.h"

/* Frees the current scene's textures, sound bank and tables, and rewinds the resource buffer cursor to the value
 * saved in the world when the scene was loaded. */
void Ghq_FreeScene(void)
{
    GameWorld *world;
    SpriteTexture *textures;
    SpriteTexture *tex;
    SoundBank *bank;
    s32 count;
    s32 i;

    Pvr_WaitRenderDone();

    world = g_world;
    textures = world->textures;
    if (textures != NULL) {
        count = world->texture_count;
        for (i = 0; i < count; i++) {
            tex = textures + i;
            if (tex != NULL) {
                if (g_renderMode == RENDER_MODE_PVR) {
                    Texture_FreeSurface(tex);
                }
                Mem_Zero(tex, 0x28);
            }
        }
    }

    world = g_world;
    if (world->sound_samples != NULL) {
        /* the bank's sample count word sits just before the samples */
        bank = (SoundBank *)((u8 *)world->sound_samples - 4);
        SoundBank_Free(bank);
        world = g_world;
        world->sound_samples = NULL;
    }

    world = g_world;
    g_resBufCur = (u8 *)world->mem.scene_data;
    world->mem.scene_data = NULL;

    world = g_world;
    world->table_1d4 = NULL;
    world->meshes = NULL;
    world->anims = NULL;
    world->effect_defs = NULL;
    world->sound_defs = NULL;
    world->fonts = NULL;
}
