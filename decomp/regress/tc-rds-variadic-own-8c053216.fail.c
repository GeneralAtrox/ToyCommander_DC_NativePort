#include "game.h"

/* A variadic function's own readable C (refused before batch 18): the thunk passes the entry stack words after
 * fmt as the variable arguments, and va_start's pointer pairs with the guest word after fmt (VAANCHOR). */
void Debug_Alertf(const char *fmt, ...)
{
    char text[1000];
    va_list args;

    va_start(args, fmt);
    (void)va_arg(args, u32); /* the control: the va_list passed on skips the first variable word */
    if (vsprintf(text, fmt, args) != -1) {
        (void)fn_8c0580b8((u32)(uintptr_t)text, 0.0f);
    }
    va_end(args);
}
