#include "game.h"

/* Subtraction on the raw 32-bit values, wrapping like the original integer code. */
static s32 sub_wrap(s32 a, s32 b)
{
    return (s32)((u32)a - (u32)b);
}

/* Computes one density table entry for index j of a fog config.
 * Below start the near density is used, above end the far density,
 * and in between the value comes from Math_LerpProgress, clamped to [0, 1]. */
static void Fog_StoreEntry(const FogConfig *cfg, f32 *entry, s32 j)
{
    s32 start = cfg->start;
    s32 end = cfg->end;
    f32 v;

    if (j < start) {
        *entry = cfg->near_density;
        return;
    }
    if (j > end) {
        *entry = cfg->far_density;
        return;
    }

    v = Math_LerpProgress(cfg->near_density, cfg->far_density, (f32)sub_wrap(end, start), (f32)sub_wrap(j, start));
    if (v < 0.0f) {
        v = 0.0f;
    }
    if (v > 1.0f) {
        v = 1.0f;
    }
    *entry = v;
}

/* Builds both fog setups from g_fogConfigs. Each table is filled from the end:
 * entry j goes to table[FOG_TABLE_SIZE - 1 - j]. */
void Fog_BuildTables(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        FogSetup *setup = &g_fogSetups[i];
        const FogConfig *cfg = &g_fogConfigs[i];
        s32 j;

        for (j = 0; j < FOG_TABLE_SIZE; j++) {
            Fog_StoreEntry(cfg, &setup->table[FOG_TABLE_SIZE - 1 - j], j);
        }

        setup->enabled = FOG_NONE;
        setup->color = FOG_NONE;
        setup->value_08 = cfg->value_10;
        setup->value_14 = cfg->value_14;
        setup->value_18 = cfg->value_18;
        setup->density = cfg->density;

        if (g_renderMode == RENDER_MODE_PVR) {
            f32 scaled = setup->density * FOG_DENSITY_SCALE;

            setup->density_reg = (u32)FOG_DENSITY_REG_BASE - (u32)sh4_ftrc(scaled);
        }
    }
}
