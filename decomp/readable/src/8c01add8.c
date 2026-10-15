#include "game.h"

/* The main fire button is down: an analog trigger past its threshold on an analog preset, else the MAIN action. */
static s32 Player_IsMainFireDown(const Viewport *vp)
{
    PadState *pad;
    InputMap *map;

    if ((g_inputPresetKind & INPUT_PRESET_ANALOG) != 0u) {
        map = vp->input_map;
        return (map->held & INPUT_ACTION_MAIN) != 0u ? 1 : 0;
    }
    pad = vp->pad;
    if ((g_inputPresetKind & INPUT_PRESET_SWAP_TRIGGERS) != 0u) {
        return pad->trigger_b > 0.59999996f ? 1 : 0;
    }
    return pad->trigger > 0.59999996f ? 1 : 0;
}

/* Main weapon fire: one shot when the fire button goes down, then more at the weapon's fire rate while it is held. */
void Player_FireMain(s32 index, Entity *unit)
{
    Viewport *vp = &g_viewports[index];
    WeaponSlot *slot = &unit->ext.unit->slots[0];
    WeaponDef *def = slot->enabled;
    const WeaponFireRate *rate;
    s32 held;
    u32 held_ticks;
    u32 since_shot;
    u32 period;
    u32 remaining;
    s32 n;
    f32 elapsed;
    f32 progress;

    if (def == NULL) {
        return;
    }

    held = Player_IsMainFireDown(vp);
    if (held != 0 && vp->fire_start == 0u) {
        vp->fire_start = g_gameTime;
        vp->last_shot = g_gameTime;
        Unit_FireGuns(unit, slot);
    } else if (held == 0 && vp->fire_start != 0u) {
        vp->fire_start = 0u;
    }

    if (vp->fire_start == 0u) {
        return;
    }

    rate = WeaponDef_GetFireRate(def, slot->level);
    held_ticks = g_gameTime - vp->fire_start;
    since_shot = g_gameTime - vp->last_shot;

    if (held_ticks > (u32)rate->delay) {
        n = (s32)(held_ticks - (u32)rate->delay);
        elapsed = (f32)n;
        if (n < 0) {
            /* n is an unsigned difference of 2^31 or more: convert it as unsigned. */
            elapsed = elapsed + 4294967296.0f;
        }
        progress = Math_LerpProgress((f32)rate->period_start,
                                     (f32)rate->period_end,
                                     (f32)rate->ramp_ticks,
                                     elapsed);
        period = (u32)sh4_ftrc(progress);
    } else {
        period = (u32)rate->period_start;
    }

    remaining = since_shot;
    while (remaining >= period) {
        Unit_FireGuns(unit, slot);
        remaining = remaining - period;
        vp->last_shot = vp->last_shot + period;
    }
}
