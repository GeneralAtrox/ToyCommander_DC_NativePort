#include "game.h"

/* Reports a resource buffer request that does not fit: the buffer's total size and the size in use once the
 * request is added. */
static void ResBuf_ReportFull(s32 line, const char *what, u32 size)
{
    u32 total;
    u32 used;

    total = (u32)(g_resBufEnd - g_resBuf);
    used = (u32)(g_resBufCur - g_resBuf) + size;
    Debug_Fatalf(g_strRessGhqSource, line, what, total, used);
}

/* Shows the error for a texture that did not load (the file error text is its argument). Does not exit. */
static void Ghq_AlertTextureError(void)
{
    char message[0x200];

    sprintf(message, g_strErrLoadTexture, g_fileErrorText);
    Debug_Alert(g_errorStream, message, 0u, 0);
}

/* Loads each texture from the resource buffer; the offsets are from the buffer's current position. */
static void Ghq_LoadTextures(SpriteTexture *textures, u32 count, const u32 *offsets)
{
    u32 i;

    for (i = 0u; i < count; i++) {
        if (Texture_LoadFromMemory(&textures[i], g_resBufCur + offsets[i], 0u) == 0u) {
            Ghq_AlertTextureError();
        }
    }
}

/* Loads a scene's GHQ tables, textures and sound bank into the current world. With with_sys_textures the system
 * texture pack is loaded too. Returns 0 when the scene's HQR file cannot be opened, else 1. */
u32 Ghq_LoadScene(const char *path, s32 with_sys_textures)
{
    GameWorld *world;
    u32 r8_entry;
    u8 *texture_table;
    u32 texture_bytes;
    u32 sys_bytes;
    u32 bank_bytes;
    SoundBank *bank;
    s32 bank_size;
    s32 upload_result;
    const char *bank_name;
    FileHandle file;
    s32 demo_index;

    r8_entry = sh4_r(8);
    g_ghqFile.offsets = g_ghqOffsets;
    if (Hqr_Open(path, &g_ghqFile) == 0) {
        Debug_Fatalf(g_strRessGhqSource, 948, g_strErrOpenHqr, path);
        return 0u;
    }

    world = g_world;
    world->mem.scene_data = Ghq_LoadTable(GHQ_SCENE_DATA, NULL);
    Scene_ApplyHeader(path);
    world = g_world;

    /* Textures: one block for the texture list, zeroed, then filled from the GHQ texture entry. */
    texture_bytes = (u32)world->texture_count * SPRITE_TEXTURE_SIZE;
    world->textures = (SpriteTexture *)ResBuf_Alloc(texture_bytes);
    if (world->textures == NULL) {
        ResBuf_ReportFull(781, g_strResBufTextures, texture_bytes);
    }
    Mem_Zero(world->textures, texture_bytes);

    texture_table = g_resBufCur;
    Ghq_LoadEntry(&g_ghqFile, GHQ_TEXTURES, texture_table);
    sh4_set_r(8, (u32)(uintptr_t)Debug_Alert);
    Ghq_LoadTextures(world->textures, (u32)world->texture_count, (const u32 *)(texture_table + 4));

    if (with_sys_textures != 0) {
        g_sysTextureCount = world->sys_texture_count;
        sys_bytes = (u32)g_sysTextureCount * SPRITE_TEXTURE_SIZE;
        g_sysTextures = (SpriteTexture *)ResBuf_Alloc(sys_bytes);
        if (g_sysTextures == NULL) {
            ResBuf_ReportFull(815, g_strResBufSysTextures, sys_bytes);
        }
    }

    /* Sounds: a count word followed by the 0x18-byte samples, uploaded to sound RAM. */
    bank_bytes = (u32)world->sound_count * 0x18u + 4u;
    bank = (SoundBank *)ResBuf_Alloc(bank_bytes);
    if (bank == NULL) {
        ResBuf_ReportFull(826, g_strResBufSounds, bank_bytes);
    }
    bank_size = Ghq_LoadEntry(&g_ghqFile, GHQ_SOUNDS, bank);
    upload_result = SoundBank_Upload(bank, bank_size);
    if (upload_result == 0) {
        if (with_sys_textures != 0) {
            bank_name = g_strSoundBankMenus;
        } else {
            bank_name = g_strSoundBankMission;
        }
        Debug_Fatalf(g_strRessGhqSource, 832, g_strErrLoadSoundBank, bank_name, bank_size);
    }
    world->sound_samples = bank->samples;

    /* The remaining tables of the scene; a fixup turns each entry's offsets into pointers. */
    world->sound_defs = Ghq_LoadTable(GHQ_SOUND_DEFS, (GhqFixupFn)SoundDef_BindWorldSamples);
    world->table_1d4 = Ghq_LoadTable(GHQ_TABLE_3, NULL);
    world->meshes = Ghq_LoadTable(GHQ_MESHES, (GhqFixupFn)Ghq_ResolveMesh);
    world->anims = Ghq_LoadTable(GHQ_ANIMS, Ghq_NoFixup);
    world->effect_defs = Ghq_LoadTable(GHQ_EFFECTS, (GhqFixupFn)Ghq_ResolveEffect);
    world->fonts = Ghq_LoadTable(GHQ_FONTS, SpriteSet_Resolve);
    g_demoData = NULL;

    if (with_sys_textures != 0) {
        Ghq_LoadSysTexturePack();
        if (g_launcherMode != 0) {
            Ghq_InitSysTextures();
        }
    } else if (g_sceneGroup == 10) {
        /* A demo scene: its data is the 50 Hz or the 60 Hz entry, when the HQR has it. */
        g_gameMode = 0;
        if (g_displayAltMode != 0u) {
            demo_index = GHQ_DEMO_50HZ;
        } else {
            demo_index = GHQ_DEMO_60HZ;
        }
        if (g_ghqFile.offsets[demo_index] != 0u) {
            g_demoData = Ghq_LoadTable(demo_index, NULL);
            g_gameMode = 2;
        }
    }

    file = g_ghqFile.file;
    if (g_fileFromHqr != 0u) {
        HqrFs_Close(file);
        g_fileFromHqr = 0u;
    } else if (file != 0) {
        if (g_fsUseGdrom != 0) {
            Fs_Close(file);
        } else {
            HostFile_Close(file);
        }
    }

    sh4_set_r(8, r8_entry);
    return 1u;
}
