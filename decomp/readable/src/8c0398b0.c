#include "game.h"

/* Returns the unit definition with the 1-based index id from the defs table. unused_count is not read. */
UnitDef *UnitDefs_Get(UnitDef **defs, s32 unused_count, s32 id)
{
    (void)unused_count;
    return defs[id - 1];
}
