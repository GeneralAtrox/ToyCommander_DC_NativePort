#include "game.h"

/* Converts an unsigned tick count to f32 (the FPU converts signed words only). */
static f32 ticks_to_f32(u32 ticks)
{
    f32 value = (f32)(s32)ticks;

    if ((s32)ticks < 0) {
        value = value + 4294967296.0f;
    }
    return value;
}

/* Fraction of the animation that has elapsed, 0 at the start. */
static f32 anim_progress(u32 elapsed, u32 duration)
{
    return ticks_to_f32(elapsed) / ticks_to_f32(duration);
}

/* *value goes from target (t = 0) to its current value (t = 1). */
static void blend_from_target(f32 *value, f32 target, f32 t)
{
    f32 current = *value;
    f32 diff = current - target;

    *value = sh4_fmac(t, diff, target);
}

/* *value goes from its current value (t = 0) to target (t = 1). */
static void blend_to_target(f32 *value, f32 target, f32 t)
{
    f32 current = *value;
    f32 diff = target - current;

    *value = sh4_fmac(t, diff, current);
}

/* The colour goes from the animation's colour (t = 0) to the current colour (t = 1), truncated. */
static void blend_color_from_target(u32 *color, const OverlayAnim *anim, f32 t)
{
    f32 start = (f32)(s32)anim->color;
    f32 diff = (f32)(s32)(*color - anim->color);

    start = sh4_fmac(t, diff, start);
    *color = (u32)sh4_ftrc(start);
}

/* The colour goes from its current value (t = 0) to the animation's colour (t = 1), truncated. */
static void blend_color_to_target(u32 *color, const OverlayAnim *anim, f32 t)
{
    u32 current = *color;
    f32 diff = (f32)(s32)(anim->color - current);

    diff = diff * t;
    *color = current + (u32)sh4_ftrc(diff);
}

static void blend_all_from_target(const OverlayAnim *anim, f32 *x, f32 *y, f32 *value_a, f32 *value_b,
                                  u32 *color, f32 t)
{
    blend_from_target(x, anim->x, t);
    blend_from_target(y, anim->y, t);
    blend_from_target(value_a, anim->param_a, t);
    blend_from_target(value_b, anim->param_b, t);
    blend_color_from_target(color, anim, t);
}

static void blend_all_to_target(const OverlayAnim *anim, f32 *x, f32 *y, f32 *value_a, f32 *value_b,
                                u32 *color, f32 t)
{
    blend_to_target(x, anim->x, t);
    blend_to_target(y, anim->y, t);
    blend_to_target(value_a, anim->param_a, t);
    blend_to_target(value_b, anim->param_b, t);
    blend_color_to_target(color, anim, t);
}

/* Starts the next cycle of a repeating animation: restart the clock and flip the phase. */
static void start_next_cycle(OverlayAnim *anim, u32 now)
{
    anim->start_time = now;
    anim->phase = (anim->phase == 0) ? 1u : 0u;
}

/* Plays overlay animation index for one frame: writes the element's x, y, value_a, value_b and colour, and
 * sets *out_done to 0 while it runs. Returns 1, or the phase for a blinking animation. */
s32 OverlayAnim_Step(s32 index, f32 *x, f32 *y, f32 *value_a, f32 *value_b, u32 *color, u32 *out_done, f32 scroll_scale)
{
    OverlayAnim *anim;
    u32 duration;
    u32 menu_waiting;
    u32 now;
    u32 elapsed;
    f32 t;
    f32 scroll;
    f32 step;
    f32 position;

    *out_done = 1;
    if (index < 0) {
        return 1;
    }
    anim = &g_overlayAnims[index];
    if (anim->duration == 0) {
        return 1;
    }
    duration = anim->duration;
    menu_waiting = g_menuFlags & MENU_FLAG_ANIMS_WAITING;
    now = g_gameTime;
    elapsed = now - anim->start_time;

    if (anim->mode == OVERLAY_ANIM_ONCE) {
        t = anim_progress(elapsed, duration);
        if (menu_waiting != 0) {
            if (elapsed > duration) {
                *x = anim->x;
                *y = anim->y;
                *value_a = anim->param_a;
                *value_b = anim->param_b;
                *color = anim->color;
                return 1;
            }
            *out_done = 0;
            blend_all_to_target(anim, x, y, value_a, value_b, color, t);
            return 1;
        }
        if (elapsed >= duration) {
            return 1;
        }
        *out_done = 0;
        blend_all_from_target(anim, x, y, value_a, value_b, color, t);
        return 1;
    }

    if (anim->mode == OVERLAY_ANIM_BLINK) {
        if (elapsed > duration) {
            start_next_cycle(anim, now);
        }
        return (s32)anim->phase;
    }

    if (anim->mode == OVERLAY_ANIM_PINGPONG) {
        if (elapsed > duration) {
            elapsed = 0;
            start_next_cycle(anim, now);
        }
        *out_done = 0;
        t = anim_progress(elapsed, anim->duration);
        if (anim->phase == 0) {
            blend_all_to_target(anim, x, y, value_a, value_b, color, t);
        } else {
            blend_all_from_target(anim, x, y, value_a, value_b, color, t);
        }
        return 1;
    }

    if (anim->mode == OVERLAY_ANIM_SCROLL) {
        if (menu_waiting != 0) {
            return 1;
        }
        if (elapsed > duration) {
            elapsed = 0;
            start_next_cycle(anim, now);
        }
        *out_done = 0;
        t = anim_progress(elapsed, anim->duration);
        scroll = scroll_scale * *value_b;
        step = (g_screenWidth + scroll) * t;
        if (anim->phase != 0) {
            position = *x + step;
            *x = position;
            if (position > g_screenWidth + scroll) {
                *x = *x - (g_screenWidth + scroll);
            }
            return 1;
        }
        position = *x - step;
        *x = position;
        if (-scroll > position) {
            *x = *x + (g_screenWidth + scroll);
        }
        return 1;
    }

    return 1;
}
