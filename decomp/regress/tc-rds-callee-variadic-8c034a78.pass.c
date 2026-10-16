#include "game.h"

/* The text of an entity id: "NULL" for 0, else its number (-1: the current entity). sprintf is variadic: buf in r4,
 * the format and the number on the stack (SHC); "varargs": "printf" makes the judge compare the number too. */
u32 fn_8c034a78(s32 param_1)
{
    s32 id = param_1;
    u32 i;

    if (id == 0) {
        for (i = 0; i < 5; i++) {
            g_id_text[i] = g_null_text[i];
        }
    } else {
        if (id == -1) {
            id = g_current_id;
        }
        sprintf(g_id_text, g_decimal_format, id);
    }
    return (u32)(uintptr_t)g_id_text;
}
