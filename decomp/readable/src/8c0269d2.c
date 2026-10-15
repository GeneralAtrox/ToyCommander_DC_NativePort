#include "game.h"

/* Copies the kind data and variables of each layer of an entity, after its body, and runs each layer's start
 * script. Returns the memory after the layers' variables. */
static u8 *SpawnLayers(Entity *entity, const EntityDesc *desc, u8 *cursor)
{
    EntityLayer *layers = ENTITY_LAYERS(entity);
    const s32 *layer_ids = ENTITY_DESC_LAYER_IDS(desc);
    s32 layer_count = ENTITY_DESC_LAYER_COUNT(desc);
    s32 i;

    for (i = 0; i < layer_count; i++) {
        const EntityLayerDef *def = WORLD_LAYER_DEFS(g_world)[layer_ids[i] - 1];

        Mem_Copy(cursor, (const u8 *)def + def->data_offset, def->data_size);
        layers[i].def = def;
        layers[i].kind = def->kind;
        layers[i].data = cursor;
        cursor += def->data_size;
    }

    for (i = 0; i < layer_count; i++) {
        const EntityLayerDef *def = WORLD_LAYER_DEFS(g_world)[layer_ids[i] - 1];
        const u8 *vars_src = (const u8 *)def + def->data_offset + def->data_size;

        Mem_Copy(cursor, vars_src, def->vars_size);
        layers[i].vars = cursor;
        cursor += def->vars_size;
        Script_Run(vars_src + def->vars_size, SCRIPT_NO_THREAD);
    }
    return cursor;
}

/* Spawns the entity with id g_currentEntityId in the zeroed memory at mem. Returns the memory after it. */
static u8 *SpawnEntity(u8 *mem, f32 pass_fr6, f32 pass_fr7, f32 pass_fr8)
{
    Entity *entity = (Entity *)mem;
    GameWorld *world;
    const EntityDesc *desc;
    s32 id;
    u8 *body;
    u8 *cursor;

    Mem_Zero(mem, ENTITY_CORE_SIZE);
    world = g_world;
    id = g_currentEntityId;
    world->entities[id - 1] = entity;
    desc = WORLD_ENTITY_DESCS(world)[id - 1];
    entity->desc = desc;
    entity->grid_stamp = 0xffffffffu;
    entity->value_84 = (u32)id;

    /* The layer records come first, then the body, the kind data and the variables. */
    body = (u8 *)(ENTITY_LAYERS(entity) + ENTITY_DESC_LAYER_COUNT(desc));
    entity->body = (RigidBody *)body;
    cursor = body;
    if (desc->kind > 0) {
        cursor = body + EntityBody_Clear(body, desc->kind);
    }

    entity->ext.base = (EntityExtBase *)cursor;
    entity->vars = cursor + ENTITY_DESC_EXT_SIZE(desc);
    ENTITY_SCRIPT_THREAD(entity) = SCRIPT_NO_THREAD;
    cursor = SpawnLayers(entity, desc, cursor);
    Script_Run((const u8 *)desc + ENTITY_DESC_SCRIPT_OFFSET(desc), SCRIPT_NO_THREAD);

    cursor = Entity_InitKinds(entity, cursor, 0.0f, pass_fr6, pass_fr7, pass_fr8);
    cursor = Entity_InitAimJoints(entity, cursor);
    return cursor;
}

/* Spawns the world's entities, ids 1 to the entity count, one after another in the memory that follows the
 * entity table. Returns the memory after the last entity. In the level world, sets g_playerLayout from the
 * players' unit mask. */
u8 *World_SpawnEntities(f32 pass_fr6, f32 pass_fr7, f32 pass_fr8)
{
    u8 *next;

    g_playerLayout = PLAYER_LAYOUT_NONE;
    g_playerUnitMask = 0u;
    g_currentEntityId = 1;
    next = (u8 *)(g_world->entities + WORLD_ENTITY_COUNT(g_world));
    while (g_currentEntityId <= WORLD_ENTITY_COUNT(g_world)) {
        next = SpawnEntity(next, pass_fr6, pass_fr7, pass_fr8);
        g_currentEntityId += 1;
    }

    if (g_world == &g_levelWorld) {
        if (g_playerUnitMask == 1u) {
            g_playerLayout = PLAYER_LAYOUT_ONE;
        } else if (g_playerUnitMask == 0xfu) {
            g_playerLayout = PLAYER_LAYOUT_FOUR;
        }
    }
    return next;
}
