#include "game.h"

/* Yaw of an entity, read from its body's rotation matrix. ENTITY_SELF is the current entity; entities of
 * kind 2 and below have no body and report 0. */
s32 Entity_GetRotY(s32 id)
{
    Entity *ent;
    s32 rot_y = 0;

    if (id == ENTITY_NONE) {
        return 0;
    }
    if (id == ENTITY_SELF) {
        id = g_currentEntityId;
    }
    ent = g_world->entities[id - 1];
    if (ent->desc->kind <= 2) {
        return 0;
    }
    Mat3_ToEuler(&ent->body->xform.rot, NULL, &rot_y, NULL);
    return rot_y;
}
