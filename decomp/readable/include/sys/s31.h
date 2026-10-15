/* S31: the game heap (a first-fit block list) and the allocator wrappers that fall back to the SDK heap. */
#ifndef S31_H
#define S31_H

/* The header in front of every heap block; the block's data follows it. */
typedef struct HeapBlock {
    u32 size;                /* data bytes after this header (a multiple of 4) */
    u32 free;                /* 1 = free, 0 = in use */
    struct HeapBlock *prev;  /* the block this one was split from (not kept up to date on merges) */
    struct HeapBlock *next;  /* next block of the list */
} HeapBlock; /* 0x10 bytes */

#endif
