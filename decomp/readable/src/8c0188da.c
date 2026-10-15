#include "game.h"

/* A tracer that was spawned but not yet fired: point it at the owner's body point, play the launch effect
 * and sound from that point, and mark it fired. */
static void Tracer_BeginFire(Tracer *tracer)
{
    Entity *owner;
    RigidBody *body;
    s32 effect_id;
    s32 sound_id;

    tracer->flags = (tracer->flags & ~TRACER_PENDING) | TRACER_FIRED;

    owner = tracer->owner;
    body = owner->body;
    RigidBody_GetPointTransform(&tracer->xform, body, tracer->point);

    effect_id = WeaponDef_GetLaunchFx(tracer->def, tracer->level);
    if (effect_id != 0) {
        Effect_Spawn(World_GetEffectDef(effect_id), 0u, &body->xform, body, (u32)tracer->point, 0u,
                     EFFECT_POS_BODY_POINT);
    }

    sound_id = WeaponDef_GetLaunchSound(tracer->def, tracer->level);
    if (sound_id != 0 && g_worldSoundsMuted == 0u) {
        Sound_Play(World_GetSoundDef(sound_id), &body->xform.pos, NULL, NULL, 0.0f, 1);
    }
}

/* Fires the pending tracers of the current world and frees the drawn ones. */
void Tracers_Update(void)
{
    GameWorld *world;
    WorldPool *pool;
    Tracer *tracer;

    world = g_world;
    pool = TRACER_POOL(world);
    if (pool->used == 0) {
        return;
    }

    tracer = (Tracer *)pool->active;
    while (tracer != NULL) {
        if ((tracer->flags & TRACER_PENDING) != 0u) {
            Tracer_BeginFire(tracer);
            Tracer_Fire(tracer);
            tracer = tracer->next;
        } else if ((tracer->flags & TRACER_DRAWN) != 0u) {
            tracer->flags = 0u;
            tracer = Tracer_Free(tracer);
        } else {
            tracer = tracer->next;
        }
    }
}
