#include "game.h"

static void Light_SetColor(ColorRgbF *color, const Vec3 *value)
{
    color->r = value->x;
    color->g = value->y;
    color->b = value->z;
}

/* Blends the colour from 'from' to 'to'; 'elapsed' of the 'span' ticks have passed. */
static void Light_FadeColor(ColorRgbF *color, const Vec3 *from, const Vec3 *to, u32 elapsed, s32 span)
{
    f32 t;
    f32 dx;
    f32 dy;
    f32 dz;

    if (span <= 0) {
        Light_SetColor(color, from);
        return;
    }
    t = (f32)(s32)elapsed / (f32)span;
    dx = to->x - from->x;
    dy = to->y - from->y;
    dz = to->z - from->z;
    color->r = sh4_fmac(t, dx, from->x);
    color->g = sh4_fmac(t, dy, from->y);
    color->b = sh4_fmac(t, dz, from->z);
}

/* Starts the next run of an emitter, if any runs are left. */
static void Emitter_Restart(Emitter *emitter, u32 elapsed)
{
    if (emitter->time_left != EMITTER_FOREVER) {
        emitter->time_left -= 1;
    }
    if (emitter->time_left == 0) {
        return;
    }
    Emitter_Start(emitter, 0, 0, NULL);
    emitter->start_time = elapsed + g_gameTime;
}

/* Sets the colour of one emitter's light for this tick: a delay, a fade from pos to dir, a hold, a fade to
 * start_pos, then the next run. EMITTER_MODE_2 restarts after the hold; EMITTER_MODE_4 skips the delay and
 * the fade in. */
static void Emitter_UpdateLight(Emitter *emitter)
{
    u32 flags;
    u32 elapsed;

    flags = emitter->flags;
    if ((flags & EMITTER_ACTIVE) == 0) {
        return;
    }
    if (emitter->time_left == 0) {
        return;
    }

    elapsed = g_gameTime - emitter->start_time;
    if ((flags & EMITTER_MODE_4) == 0) {
        if ((s32)elapsed <= emitter->a.value) {
            Light_SetColor(&emitter->light.color, &emitter->pos.value);
            return;
        }
        elapsed -= (u32)emitter->a.value;
        if ((s32)elapsed <= emitter->b.value) {
            Light_FadeColor(&emitter->light.color, &emitter->pos.value, &emitter->dir.value, elapsed,
                            emitter->b.value);
            return;
        }
        elapsed -= (u32)emitter->b.value;
    }

    if ((s32)elapsed <= emitter->c.value) {
        Light_SetColor(&emitter->light.color, &emitter->dir.value);
        return;
    }
    elapsed -= (u32)emitter->c.value;
    if ((flags & EMITTER_MODE_2) != 0) {
        Emitter_Restart(emitter, elapsed);
        return;
    }

    if ((s32)elapsed <= emitter->d.value) {
        Light_FadeColor(&emitter->light.color, &emitter->dir.value, &emitter->start_pos, elapsed,
                        emitter->d.value);
        return;
    }
    elapsed -= (u32)emitter->d.value;
    Light_SetColor(&emitter->light.color, &emitter->start_pos);
    if ((flags & EMITTER_MODE_4) != 0) {
        if ((s32)elapsed <= emitter->a.value) {
            return;
        }
        elapsed -= (u32)emitter->a.value;
    }
    Emitter_Restart(emitter, elapsed);
}

/* Advances the colour animation of every emitter on the light list. */
void Lights_UpdateAnimations(void)
{
    Emitter *emitter;

    emitter = (Emitter *)g_lightList;
    while (emitter != NULL) {
        Emitter_UpdateLight(emitter);
        emitter = (Emitter *)emitter->light.next;
    }
}
