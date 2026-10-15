#include "game.h"

/* Animation event handler for g_animEventEntity. ANIM_EVENT_EFFECT starts an effect that follows a body point;
 * ANIM_EVENT_SOUND plays a sound at the body's position. Other codes do nothing. */
void Entity_OnAnimEvent(s32 code, u32 id, u32 point)
{
    Entity *entity = g_animEventEntity;
    RigidBody *body;
    BodyModel *model;
    Transform *entry;
    Transform origin;
    const EffectDef *def;

    if (code == ANIM_EVENT_EFFECT) {
        body = entity->body;
        model = body->model;
        if (point >= (u32)model->point_count) {
            return;
        }
        entry = body->points + point;
        if (entry == NULL) {
            return;
        }

        /* The effect starts at the point's transform, moved by the body's position. */
        origin.rot = entry->rot;
        origin.pos.x = entry->pos.x + body->xform.pos.x;
        origin.pos.y = entry->pos.y + body->xform.pos.y;
        origin.pos.z = entry->pos.z + body->xform.pos.z;

        def = World_GetEffectDef((s32)id);
        Effect_Spawn(def, 0u, &origin, body, point, 0u, EFFECT_POS_BODY_POINT);
    } else if (code == ANIM_EVENT_SOUND) {
        body = entity->body;
        Entity_PlaySoundAt(entity, (s32)id, &body->xform.pos);
    }
}
