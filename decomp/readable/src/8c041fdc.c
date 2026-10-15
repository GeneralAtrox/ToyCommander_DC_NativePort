#include "game.h"

/* Sound position callback for an entity: reports the entity's velocity and position, and a gain of 1 unless
 * world sounds are muted. A halted entity reports nothing and returns 0. */
s32 Sound_PosEntity(void *arg, Vec3 *pos, Vec3 *vel, f32 *pitch, s32 *positional, s32 want_pitch, f32 *gain)
{
    Entity *entity;
    RigidBody *body;

    (void)pitch;
    (void)positional;
    (void)want_pitch;

    entity = (Entity *)arg;
    if ((entity->state_flags & ENTITY_STATE_HALTED) != 0u) {
        return 0;
    }

    if (g_worldSoundsMuted == 0u) {
        *gain = 1.0f;
    } else {
        *gain = 0.0f;
    }

    body = entity->body;
    if (entity->desc->kind >= ENTITY_KIND_FIRST_BODY) {
        *vel = body->dyn.velocity;
    } else {
        vel->x = 0.0f;
        vel->y = 0.0f;
        vel->z = 0.0f;
    }

    *pos = body->xform.pos;
    return 1;
}
