#include "game.h"

/* Converts a game-time word to f32, reading it as unsigned. */
static f32 GameTime_ToFloat(u32 time)
{
    s32 signed_time = (s32)time;
    f32 result = (f32)signed_time;

    if (signed_time < 0) {
        result = result + 4294967296.0f;
    }
    return result;
}

/* Clears an entity's hit state 250 ticks after it was hit, and zeroes its hit time. */
void Entity_ExpireHit(Entity *e)
{
    f32 now;
    f32 expire_time;

    if ((e->state_flags & ENTITY_STATE_HIT) == 0) {
        return;
    }

    now = GameTime_ToFloat(g_gameTime);
    expire_time = GameTime_ToFloat(e->hit_time) + 250.0f;
    if (now > expire_time) {
        e->state_flags = e->state_flags & ~ENTITY_STATE_HIT;
        e->hit_time = 0u;
    }
}
