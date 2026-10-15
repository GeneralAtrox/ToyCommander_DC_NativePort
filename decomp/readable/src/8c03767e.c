#include "game.h"

/* Converts an unsigned 32-bit count to f32: a signed convert, plus 2^32 when the top bit is set. */
static f32 U32ToF32(u32 value)
{
    f32 result = (f32)(s32)value;

    if ((s32)value < 0) {
        result = result + 4294967296.0f;
    }
    return result;
}

/* Advances the physics by one frame: splits the frame's ticks into fixed substeps (carrying the leftover ticks to
 * the next frame), scales the time step by the substep count and runs the list updates once per substep. */
void World_StepPhysics(f32 step)
{
    GameWorld *world;
    SpatialGrid *grid;
    u32 frame_ticks;
    u32 substep_ticks;
    u32 substep_count;
    u32 leftover;
    u32 remaining;
    s32 clear_hits;

    frame_ticks = g_frameTicks;
    if (frame_ticks <= 0x18u) {
        substep_ticks = 8;
        substep_count = Shc_DivU32(8, frame_ticks);
    } else {
        substep_ticks = Shc_DivU32(3, frame_ticks);
        substep_count = 3;
    }

    leftover = frame_ticks - substep_ticks * substep_count;
    g_substepRemainder = g_substepRemainder + leftover;
    if (g_substepRemainder >= substep_ticks) {
        substep_count = substep_count + 1;
        g_substepRemainder = g_substepRemainder - substep_ticks;
    }

    if (substep_count == 0) {
        substep_count = 1;
    }

    g_timeStep = g_timeStep / U32ToF32(substep_count);
    g_frameTicks = Shc_DivU32(substep_count, g_frameTicks);

    world = g_world;
    grid = world->mem.grid;
    grid->frame++;

    clear_hits = 1;
    for (remaining = substep_count; remaining != 0; remaining--) {
        Physics_UpdateListB();
        Units_UpdateListB(clear_hits, step);
        Units_UpdateListBMeshes();
        Units_ControlListB(remaining == 1);
        World_CollideListB();
        clear_hits = 0;
    }

    g_frameTicks = frame_ticks;
    g_timeStep = U32ToF32(frame_ticks);
}
