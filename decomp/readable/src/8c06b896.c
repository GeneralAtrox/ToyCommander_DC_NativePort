#include "game.h"

/* Returns the file name part of a path: the text after the last '\' or ':',
 * or the whole path when it has neither. */
const char *Lib_PathFileName(const char *path)
{
    const char *p = path + strlen(path);

    if (p == path) {
        return p;
    }

    for (;;) {
        u8 c = (u8)*p;

        if (c == '\\' || c == ':') {
            return p + 1;
        }
        p = p - 1;
        if (p == path) {
            return p;
        }
    }
}
