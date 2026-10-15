#include "game.h"

/* Runs the per-kind control function (kinds 10, 11, 12) of every live entity on list B. Halted entities and
 * entities whose body is disabled are skipped. */
void Units_ControlListB(s32 drive)
{
    GameWorld *world = g_world;
    Entity *entity;

    if (world->list_b_count == 0) {
        return;
    }
    entity = world->list_b;
    while (entity != NULL) {
        if ((entity->state_flags & ENTITY_STATE_HALTED) == 0 &&
            (entity->body->flags & RIGID_DISABLED) == 0) {
            switch (entity->desc->kind) {
            case 10:
                Unit_ControlK10(entity, drive);
                break;
            case 11:
                Unit_ControlK11(entity, drive);
                break;
            case 12:
                Unit_ControlK12(entity, drive);
                break;
            default:
                break;
            }
        }
        entity = entity->ext.b->next;
    }
}
