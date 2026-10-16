/* Platform layer: the SHC compiler's runtime helpers that have no readable C. Shc_BlockCopy (8c081c2c) is the block
 * move the compiler emits for a struct assignment: size bytes (r0) from src (r2) to dst (r1); the original copies
 * words, unrolled, and the sizes it gets are multiples of 4. */
#include "game.h"
#include "platform.h"

void Shc_BlockCopy(u32 size, void *dst, const void *src) { memmove(dst, src, size); }
