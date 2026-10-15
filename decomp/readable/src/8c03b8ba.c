#include "game.h"

/* 1 when the unit's kind is unarmed (UNIT_DEF_UNARMED in its UnitDef), else 0.
 * A unit without a definition is not unarmed. */
s32 Unit_IsUnarmed(Entity *unit)
{
    UnitExt *ext = ENTITY_UNIT(unit);
    UnitDef *def = UNIT_DEF(ext);

    if (def == NULL) {
        return 0;
    }
    return (def->flags & UNIT_DEF_UNARMED) != 0;
}
