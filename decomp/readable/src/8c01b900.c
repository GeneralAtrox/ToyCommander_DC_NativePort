#include "game.h"

/* Edge-detects one analog trigger against its TRIGGER_LATCH_* bit. Returns 1 on the press that sets the latch
 * (the trigger is above 0.6); the latch clears once the trigger falls below 0.1. */
static s32 TriggerLatchEdge(Viewport *vp, f32 trigger, u32 latchBit)
{
    u32 latch = vp->trigger_latch;

    if (trigger > 0.59999996f) {
        if ((latch & latchBit) == 0) {
            vp->trigger_latch = latch | latchBit;
            return 1;
        }
        return 0;
    }
    if (0.099999994f > trigger) {
        if ((latch & latchBit) != 0) {
            vp->trigger_latch = latch & ~latchBit;
        }
    }
    return 0;
}

/* Item buttons of one player: the triggers (or, with the analog preset, the secondary and main actions) load and
 * unload items, and the cycle action selects the next item. */
void Player_UpdateItemButtons(s32 index)
{
    Viewport *vp = &g_viewports[index];
    InputMap *inputMap = vp->input_map;
    s32 loadPressed = 0;
    s32 unloadPressed = 0;

    if ((g_inputPresetKind & INPUT_PRESET_ANALOG) == 0) {
        PadState *pad = vp->pad;
        f32 firstTrigger;
        f32 secondTrigger;
        u32 firstBit;
        u32 secondBit;

        if ((g_inputPresetKind & INPUT_PRESET_SWAP_TRIGGERS) == 0) {
            firstTrigger = pad->trigger;
            secondTrigger = pad->trigger_b;
            firstBit = TRIGGER_LATCH_A;
            secondBit = TRIGGER_LATCH_B;
        } else {
            firstTrigger = pad->trigger_b;
            secondTrigger = pad->trigger;
            firstBit = TRIGGER_LATCH_B;
            secondBit = TRIGGER_LATCH_A;
        }
        loadPressed = TriggerLatchEdge(vp, firstTrigger, firstBit);
        unloadPressed = TriggerLatchEdge(vp, secondTrigger, secondBit);
    } else {
        loadPressed = (inputMap->pressed & INPUT_ACTION_SECONDARY) != 0;
        unloadPressed = (inputMap->pressed & INPUT_ACTION_MAIN) != 0;
    }

    if (loadPressed != 0) {
        if (vp->watched != NULL) {
            Player_LoadItem(index);
        }
    } else if (unloadPressed != 0) {
        Player_UnloadItem(index);
    }

    if ((inputMap->pressed & INPUT_ACTION_CYCLE) != 0) {
        Player_SelectNextItem(index);
    }
}
