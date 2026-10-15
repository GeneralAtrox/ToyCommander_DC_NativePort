#include "game.h"

/* The 32-bit pattern of a float, for a variadic argument that takes it as a word. */
static u32 float_bits(f32 value)
{
    union {
        f32 f;
        u32 u;
    } bits;

    bits.f = value;
    return bits.u;
}

/* Runs the timing overlay for up to frames frames (stops early when a render is pending), drawing the
 * timings as text while render mode is PVR. Returns the render mode. */
u32 Bench_Run(s32 frames, u32 text_argb)
{
    s32 frame_open;
    s32 mouse_cursor_saved;
    s32 scene_on;
    f32 total_seconds;
    f32 fps;

    mouse_cursor_saved = g_mouseCursorOn;
    frame_open = g_frameIsOpenFn();
    if (g_renderMode == RENDER_MODE_PVR) {
        Pvr_RecordLists();
    }
    if (frame_open != 0) {
        g_frameEndFn();
    }

    g_mouseCursorOn = 1;
    while (g_mouseButtons != 0) {
        (void)App_Idle();
    }

    g_spriteDepthAlpha = 0.9999999f;
    Timer_Reset(&g_benchTotalTimer);
    g_textColor = text_argb;
    g_textOutlineColor = TEXT_NO_OUTLINE;

    while (frames != 0) {
        Timer_Reset(&g_benchTimer);
        (void)App_Idle();
        g_benchSystemTicks = Timer_Lap(&g_benchTimer);
        if (g_mouseButtons != 0) {
            break;
        }

        Timer_Reset(&g_benchTimer);
        scene_on = 0;
        if (g_renderMode == RENDER_MODE_PVR) {
            scene_on = Pvr_BeginSceneReplay();
        }

        if (scene_on != 0) {
            /* Lines are stacked one glyph height apart, starting 30 units down. */
            if (g_blinkOn != 0) {
                Text_Printf(10.0f, 30.0f, g_strBenchTitle, float_bits(10.0f));
            }
            Text_Printf(10.0f, g_defaultFont.glyph_h + 30.0f, g_strBenchSystem, g_benchSystemTicks);
            Text_Printf(10.0f, 2.0f * g_defaultFont.glyph_h + 30.0f, g_strBenchScene, g_benchSceneTicks);

            total_seconds = Timer_TicksToSeconds(g_benchTotalTicks);
            Text_Printf(10.0f, 3.0f * g_defaultFont.glyph_h + 30.0f, g_strBenchTotal, g_benchTotalTicks,
                        float_bits(total_seconds));
            if (g_benchTotalTicks != 0) {
                fps = 1.0f / Timer_TicksToSeconds(g_benchTotalTicks);
                Text_Printf(10.0f, 4.0f * g_defaultFont.glyph_h + 30.0f, g_strBenchFps, float_bits(fps));
            }

            g_frameEndFn();
        }

        g_benchSceneTicks = Timer_Lap(&g_benchTimer);
        if (frames > 0) {
            frames -= 1;
        }
        g_benchTotalTicks = Timer_Lap(&g_benchTotalTimer);
    }

    while (g_mouseButtons != 0) {
        (void)App_Idle();
    }

    g_mouseCursorOn = mouse_cursor_saved;
    if (frame_open != 0) {
        if (g_renderMode == RENDER_MODE_PVR) {
            (void)Pvr_BeginSceneReplay();
        }
    }

    return g_renderMode;
}
