#include "game.h"

/* True when one of the four bytes of w is zero. */
static int word_has_zero(u32 w)
{
    return ((w & 0x000000FFu) == 0u) || ((w & 0x0000FF00u) == 0u) ||
           ((w & 0x00FF0000u) == 0u) || ((w & 0xFF000000u) == 0u);
}

/* strcpy. When dst and src are both 4-byte aligned, the words before the one holding the terminator are
 * copied a word at a time; the rest is copied a byte at a time, the terminator included. */
void Shc_StrCpyUnaligned(char *dst, const char *src, u32 saved_r4)
{
    char *d = dst;
    const char *s = src;
    u32 *dst_word;
    const u32 *src_word;

    (void)saved_r4;

    if ((((uintptr_t)dst | (uintptr_t)src) & 3u) == 0u) {
        dst_word = (u32 *)dst;
        src_word = (const u32 *)src;
        while (!word_has_zero(*src_word)) {
            *dst_word = *src_word;
            dst_word++;
            src_word++;
        }
        d = (char *)dst_word;
        s = (const char *)src_word;
    }

    while (*s != '\0') {
        *d = *s;
        d++;
        s++;
    }
    *d = '\0';
}
