#include "game.h"

/* Reads the next word of the demo data and moves the cursor past it. */
static u32 DemoFrame_ReadWord(const u8 **cursor)
{
    u32 word = *(const u32 *)*cursor;

    *cursor += 4u;
    return word;
}

/* Reads the next float of the demo data and moves the cursor past it. */
static f32 DemoFrame_ReadFloat(const u8 **cursor)
{
    f32 value = *(const f32 *)*cursor;

    *cursor += 4u;
    return value;
}

/* Plays the next frame of the recorded demo. A frame sets the game time and time step, then the pad and input
 * state of each player; a field the frame does not carry keeps its last value. Past the last frame the time
 * advances by a fixed step and the players are cleared. The screen fades out near the end of the demo. */
void Demo_PlayFrame(void)
{
    const DemoHeader *demo = g_demoData;
    const u8 *cursor = g_demoCursor;
    const u8 *end = (const u8 *)demo + demo->size;
    s32 playerCount = demo->player_count;
    s32 i;

    if (cursor < end) {
        f32 ticksValue;

        g_gameTime = DemoFrame_ReadWord(&cursor);
        g_demoTime = g_gameTime;
        if (g_demoTime > demo->end_time - DEMO_FADE_MS) {
            Screen_FadeOut(0xff000000u, DEMO_FADE_MS);
        }

        g_timeStep = DemoFrame_ReadFloat(&cursor);
        g_demoTimeStep = g_timeStep;

        /* The float to integer conversion takes values below 2^31; larger ones are shifted down by 2^32 first. */
        if (g_timeStep > 2147483648.0f) {
            ticksValue = g_timeStep - 4294967296.0f;
        } else {
            ticksValue = g_timeStep;
        }
        g_frameTicks = (u32)sh4_ftrc(ticksValue);

        {
            DemoPlayer *player = g_demoPlayers;
            Viewport *viewport = g_viewports;

            for (i = 0; i < playerCount; i++) {
                PadSlot *pad;
                InputMap *inputMap;
                u32 fields;

                while ((viewport->flags & VIEWPORT_PLAYER) == 0u) {
                    viewport++;
                }
                pad = VIEWPORT_PAD_SLOT(viewport);
                inputMap = VIEWPORT_INPUT_MAP(viewport);

                fields = DemoFrame_ReadWord(&cursor);
                player->flags = fields;

                if ((fields & DEMO_HAS_STICK_X) != 0u) {
                    player->stick_x = DemoFrame_ReadFloat(&cursor);
                }
                pad->stick_x = player->stick_x;

                if ((fields & DEMO_HAS_STICK_Y) != 0u) {
                    player->stick_y = DemoFrame_ReadFloat(&cursor);
                }
                pad->stick_y = player->stick_y;

                if ((fields & DEMO_HAS_TRIGGER) != 0u) {
                    player->trigger = DemoFrame_ReadFloat(&cursor);
                }
                pad->trigger = player->trigger;

                if ((fields & DEMO_HAS_TRIGGER_B) != 0u) {
                    player->trigger_b = DemoFrame_ReadFloat(&cursor);
                }
                pad->trigger_b = player->trigger_b;

                if ((fields & DEMO_HAS_PRESSED) != 0u) {
                    player->pressed = DemoFrame_ReadWord(&cursor);
                }
                inputMap->pressed = player->pressed;

                if ((fields & DEMO_HAS_RELEASED) != 0u) {
                    player->released = DemoFrame_ReadWord(&cursor);
                }
                inputMap->released = player->released;

                if ((fields & DEMO_HAS_HELD) != 0u) {
                    player->held = DemoFrame_ReadWord(&cursor);
                }
                inputMap->held = player->held;

                viewport++;
                player++;
            }
        }
        g_demoCursor = cursor;
    } else {
        g_gameTime = g_demoTime + FIXED_FRAME_MS;
        g_frameTicks = FIXED_FRAME_MS;
        g_timeStep = (f32)FIXED_FRAME_MS;

        if (playerCount > 0) {
            Viewport *viewport = g_viewports;

            for (i = 0; i < playerCount; i++) {
                PadSlot *pad;
                InputMap *inputMap;

                while ((viewport->flags & VIEWPORT_PLAYER) == 0u) {
                    viewport++;
                }
                pad = VIEWPORT_PAD_SLOT(viewport);
                pad->stick_x = 0.0f;
                pad->stick_y = 0.0f;
                pad->trigger = 0.0f;
                pad->trigger_b = 0.0f;

                inputMap = VIEWPORT_INPUT_MAP(viewport);
                inputMap->pressed = 0u;
                inputMap->released = 0u;
                inputMap->held = 0u;

                viewport++;
            }
        }
    }
}
