#include "game.h"

/* Converts an unsigned word to f32 the way the SH4 code does: through the signed conversion, then 2^32 added
 * back for a word with its top bit set. */
static f32 WordToF32(u32 value)
{
    f32 result = (f32)(s32)value;

    if ((s32)value < 0) {
        result = result + 4294967296.0f;
    }
    return result;
}

/* Ext word 0x8c is not declared in EntityExtBase (MISSING FIELD); zero means the mesh is drawn prelit. */
static u32 Entity_IsPrelit(const Entity *e)
{
    const u8 *ext = (const u8 *)e->ext.base;

    return (*(const u32 *)(ext + 0x8c) == 0) ? 1u : 0u;
}

/* A body in a flow is drawn black, with the flow's direction, speed and depth as its colours. */
static void Entity_UseFlowOverride(const ZoneFlow *flow)
{
    g_overrideBlack.color0.r = flow->dir.y;
    g_overrideBlack.color0.g = flow->dir.z;
    g_overrideBlack.color0.b = flow->speed;
    g_overrideBlack.color1 = g_overrideBlack.color0;
    g_overrideBlack.alpha = flow->dir.x;
    g_materialOverride = &g_overrideBlack;
    g_materialOverrideWeight = flow->depth;
}

/* Draws the body's meshes and sets up the lights. Returns whether a material override is in use. */
static u32 Entity_DrawBodyMeshes(Entity *e, u32 overridden)
{
    MeshNode *node = (MeshNode *)e->body;
    Vec3 *corners = (Vec3 *)e->unknown_04;
    EntityExtBase *ext;
    u32 mode;

    if (node->mesh == NULL) {
        return overridden;
    }
    if ((e->state_flags & ENTITY_STATE_BLOCKING) == 0) {
        return overridden;
    }

    if ((e->state_flags & ENTITY_STATE_DAMAGEABLE) != 0) {
        ext = e->ext.base;
        if (ext->value_114 != 0 && Viewport_IsWatching(e) != 0) {
            overridden = 1;
            g_materialOverride = &g_overrideYellow;
            g_materialOverrideWeight = sh4_fmac(0.5f, Math_Cos((s32)(100u * g_gameTime)), 0.5f);
        }
    }

    MeshNode_GetBoundCorners(node, corners);
    if (MeshNode_CullToFrustum(node) == 0) {
        return overridden;
    }
    if (Occluders_BoxVisible(corners) == 0) {
        return overridden;
    }

    if ((e->state_flags & ENTITY_STATE_FLAG_1000000) != 0 &&
        (e->state_flags & ENTITY_STATE_HALTED_A) == 0 && overridden == 0) {
        MeshNode_DrawPrelit(node, Entity_IsPrelit(e));
        return overridden;
    }

    if ((e->state_flags & ENTITY_STATE_NO_GRID) != 0) {
        Light_SetList(NULL);
        Lights_AddWorldLights();
        MeshNode_Draw(node, 2u);
        return overridden;
    }

    Light_SetList(NULL);
    Lights_AddWorldLights();
    Lights_AddInGridRange(&e->grid);

    ext = e->ext.base;
    if ((e->state_flags & ENTITY_STATE_IN_FLOW) != 0) {
        Entity_UseFlowOverride(&ENTITY_EXT_FLOW(ext));
        overridden = 1;
    }

    mode = Entity_IsPrelit(e);
    if (g_sceneIsGroup9 != 0) {
        mode |= 2u;
    } else if ((e->state_flags & ENTITY_STATE_HALTED_A) == 0 && g_useFirstViewport == 0) {
        mode |= 2u;
    }
    MeshNode_Draw(node, mode);
    return overridden;
}

/* Draws entity e's body. A recent hit fades the body red, a damaged body that is watched turns yellow, and a
 * body in a flow turns black; the override is cleared when done. */
void Entity_DrawBody(Entity *e)
{
    u32 overridden = 0;

    if ((e->state_flags & ENTITY_STATE_HIT) != 0) {
        f32 hit_end = WordToF32(e->hit_time) + 250.0f;

        if (!(WordToF32(g_gameTime) > hit_end)) {
            f32 elapsed = WordToF32(g_gameTime - e->hit_time);

            g_materialOverride = &g_overrideRed;
            g_materialOverrideWeight = (1.0f - elapsed * 0.0039999997f) * 0.79999995f;
            overridden = 1;
        }
    }

    overridden = Entity_DrawBodyMeshes(e, overridden);
    if (overridden != 0) {
        g_materialOverride = NULL;
        g_materialOverrideWeight = 0.0f;
    }
}
