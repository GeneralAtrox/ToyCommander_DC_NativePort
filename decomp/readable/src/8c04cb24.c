#include "game.h"

/* Copies the next ';'-separated item from list into item and NUL-terminates it.
   Returns the position just past the separator, or NULL when list is NULL or empty. */
const char *Str_NextListItem(const char *list, char *item)
{
    const char *src = list;
    char *dst = item;

    if (src == 0 || *src == '\0') {
        return 0;
    }

    while (*src != '\0' && *src != ';') {
        *dst = *src;
        dst++;
        src++;
    }
    *dst = '\0';

    if (*src != '\0') {
        src++;
    }
    return src;
}
