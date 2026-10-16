/* Platform layer: the Shinobi heap (syMallocInit, syMalloc, syFree) over guest RAM (heap.c). Sys_Init (hw.c) hands
 * it the region the original start-up did: from the end of the boot file's BSS to the end of main RAM. The game's
 * own Mem_AllocAligned32 still adds its own alignment on top. */
#include "game.h"
#include "platform.h"

static Heap g_sy_heap;

void syMallocInit(void *heap, u32 size) { heap_init(&g_sy_heap, "heap", heap, size); }

void syMallocFinish(void) { heap_finish(&g_sy_heap); }

void *syMalloc(u32 size) { return heap_alloc(&g_sy_heap, size); }

void syFree(void *ptr) { (void)heap_free(&g_sy_heap, ptr); }
