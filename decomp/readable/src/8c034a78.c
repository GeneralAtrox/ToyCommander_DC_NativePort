#include "game.h"

/* sprintf is called with the id as a variadic argument (game.h declares it without "..."). */
typedef s32 (*VarSprintfFn)(char *buf, const char *fmt, ...);

/* Entity id as text for debug output: "NULL" for no entity, otherwise the decimal id.
 * ENTITY_SELF names the current entity. The result is always g_entityIdText. */
const char *Entity_IdText(s32 id)
{
    char *text = g_entityIdText;
    s32 i;

    if (id == ENTITY_NONE) {
        /* "NULL" plus its terminating zero */
        for (i = 0; i < 5; i++) {
            text[i] = g_entityIdNull[i];
        }
        return text;
    }
    if (id == ENTITY_SELF) {
        id = g_currentEntityId;
    }
    ((VarSprintfFn)sprintf)(text, g_entityIdFormat, id);
    return text;
}
