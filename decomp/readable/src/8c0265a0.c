#include "game.h"

/* Copies the scene header (g_world->mem.scene_data) into the world: the counts, and each table as a pointer into
 * the header's block, relocated where it holds offsets. Then the global variables and the occluders are placed
 * in the world's buffers. A version mismatch is reported by Debug_Fatalf, and the load carries on regardless. */
void Scene_ApplyHeader(const char *path)
{
    GameWorld *world = g_world;
    SceneHeader *scene = world->mem.scene_data;
    s32 occluder_count;
    u32 i;

    if (scene->version < SCENE_VERSION) {
        Debug_Fatalf(g_strLoadSceneSource, 0x58, g_strBadCompilerVersion,
                     (u32)(uintptr_t)path, scene->version, SCENE_VERSION);
    } else if (scene->version > SCENE_VERSION) {
        Debug_Fatalf(g_strLoadSceneSource, 0x5d, g_strBadInterpreterVersion,
                     SCENE_VERSION, scene->version, (u32)(uintptr_t)path);
    }

    for (i = 0; i < 3; i++) {
        world->header_words[i] = scene->words[i];
    }
    world->word_10 = scene->word_10;

    world->locator_count = scene->locator_count;
    world->locators = (Transform *)((u8 *)scene + scene->locators);

    world->script_count = scene->script_count;
    world->scripts = (const u16 **)((u8 *)scene + scene->scripts);
    Reloc_Offsets((u32 *)world->scripts, world->script_count);

    world->grid_object_count = scene->zone_count;
    world->zones = (Zone *)((u8 *)scene + scene->zones);
    Scene_ScaleGravityZones();

    world->var_count = scene->var_count;
    world->var_offsets = (u32 *)((u8 *)scene + scene->var_offsets);
    world->vars_size = scene->vars_size;
    world->global_vars = world->mem.buffer_d8_cur;
    Mem_Copy(world->global_vars, world->var_offsets + world->var_count, world->vars_size);
    Reloc_VarOffsets(world->var_offsets, world->var_count, world->global_vars);
    world->mem.buffer_d8_cur += world->vars_size;

    world->layer_def_count = scene->layer_def_count;
    world->layer_defs = (const EntityLayerDef **)((u8 *)scene + scene->layer_defs);
    Reloc_Offsets((u32 *)world->layer_defs, world->layer_def_count);

    world->script_blob_count = scene->script_blob_count;
    world->script_blobs = (ScriptBlob **)((u8 *)scene + scene->script_blobs);
    Reloc_Offsets((u32 *)world->script_blobs, world->script_blob_count);

    world->entity_count = scene->entity_count;
    world->entity_descs = (const EntityDesc **)((u8 *)scene + scene->entity_descs);
    Reloc_Offsets((u32 *)world->entity_descs, world->entity_count);

    world->unit_def_count = scene->unit_def_count;
    world->unit_defs = (UnitDef **)((u8 *)scene + scene->unit_defs);
    Reloc_Offsets((u32 *)world->unit_defs, world->unit_def_count);
    Scene_RelocUnitDefs();

    world->weapon_def_count = scene->weapon_def_count;
    world->weapon_defs = (WeaponDef **)((u8 *)scene + scene->weapon_defs);
    Reloc_Offsets((u32 *)world->weapon_defs, world->weapon_def_count);
    Scene_RelocWeaponDefs();

    world->mem.occluder_block = (GridDesc *)((u8 *)scene + scene->occluder_block);
    world->mem.occluders = (Occluder *)((u8 *)world->mem.occluder_block + OCCLUDER_BLOCK_HEADER);
    occluder_count = world->mem.occluder_block->occluder_count;
    world->mem.occluder_cells = (const u8 *)world->mem.occluders + occluder_count * OCCLUDER_SIZE;

    world->entities = (Entity **)world->mem.buffer_d8_cur;

    world->value_190 = scene->value_6c;
    world->value_194 = scene->value_68;
    world->value_198 = scene->value_70;
    world->value_1a4 = scene->value_74;
    world->sound_count = scene->sound_count;
    world->texture_count = scene->texture_count;
    world->sys_texture_count = scene->sys_texture_count;
    world->value_1ac = scene->value_84;
}
