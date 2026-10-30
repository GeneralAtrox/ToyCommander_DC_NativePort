#include "game.h"

/* Returns 1 when the entity's animation has ended (bit 0x2 of anim_result), 0 otherwise or for no entity.
 * r4 is left holding the entity's kind data (0 for no entity). */
s32 Entity_AnimEndedById(s32 id)
{
    GameWorld *world;
    Entity *entity;
    EntityExtBase *ext;

    if (id == ENTITY_NONE) {
        sh4_set_r(4, 0);
        return 0;
    }
    if (id == ENTITY_SELF) {
        id = g_currentEntityId;
    }
    world = g_world;
    entity = world->entities[id - 1];
    ext = entity->ext.base;
    sh4_set_r(4, (u32)(uintptr_t)ext);
    if ((ext->anim_result & 0x2) == 0) {
        return 0;
    }
    return 1;
}
