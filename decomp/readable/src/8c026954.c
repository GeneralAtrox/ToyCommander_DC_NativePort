#include "game.h"

/* Zeroes an entity's body, sized by the entity kind, and returns that size (0 for an unknown kind). */
s32 EntityBody_Clear(void *body, s32 kind)
{
    s32 size;

    switch (kind) {
    case ENTITY_KIND_HOOK:
        size = ENTITY_BODY_SIZE_KIND1;
        break;
    case ENTITY_KIND_XFORM:
    case ENTITY_KIND_CALLBACK:
        size = ENTITY_BODY_SIZE_XFORM;
        break;
    case ENTITY_KIND_LIGHT:
        size = ENTITY_BODY_SIZE_EMITTER;
        break;
    case 5:
    case ENTITY_KIND_PICKUP:
        size = ENTITY_BODY_SIZE_MESH;
        break;
    case ENTITY_KIND_PHYSICS:
    case ENTITY_KIND_TARGET:
    case ENTITY_KIND_UNIT:
        size = ENTITY_BODY_SIZE_RIGID;
        break;
    case ENTITY_KIND_UNIT_K10:
        size = ENTITY_BODY_SIZE_K10;
        break;
    case ENTITY_KIND_UNIT_K11:
        size = ENTITY_BODY_SIZE_K11;
        break;
    case ENTITY_KIND_UNIT_K12:
        size = ENTITY_BODY_SIZE_K12;
        break;
    default:
        size = 0;
        break;
    }

    Mem_Zero(body, (u32)size);
    return size;
}
