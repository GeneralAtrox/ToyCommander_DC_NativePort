#include "game.h"

/* Swaps the first byte of a and b, n times. The pointers do not advance,
   so an even n leaves both bytes unchanged. */
void Mem_SwapBytes(void *a, void *b, s32 n)
{
    u8 *first = (u8 *)a;
    u8 *second = (u8 *)b;
    u8 tmp;

    while (n > 0) {
        tmp = *second;
        *second = *first;
        *first = tmp;
        n--;
    }
}
