#include "game.h"

/* A 12-byte entry of the list at object word 0x38: a start value and flags at byte 9. */
typedef struct SpanEntry {
    u32 start;      /* 0x00 */
    u8 unknown_04[5];
    u8 flags;       /* 0x09: both low bits set = skip this entry */
    u8 unknown_0a[2];
} SpanEntry;

enum { SPAN_ENTRY_SKIP = 3 };

/* Advances the object's cursor (word 0x4c) past entries flagged SPAN_ENTRY_SKIP, then sets
 * word 0x64 to word 0x24 + the current entry's start - 1. */
void Span_AdvanceCursor(void *object)
{
    s32 param_1 = (s32)(uintptr_t)object;
    u8 *obj = (u8 *)(uintptr_t)(u32)param_1;
    s32 *cursor = (s32 *)(obj + 0x4c);
    s32 count = *(s32 *)(obj + 0x44);
    SpanEntry *entries = *(SpanEntry **)(obj + 0x38);
    SpanEntry *entry;

    while (*cursor < count && (entries[*cursor].flags & SPAN_ENTRY_SKIP) == SPAN_ENTRY_SKIP) {
        (*cursor)++;
    }

    entry = &entries[*cursor];
    *(u32 *)(obj + 0x64) = *(u32 *)(obj + 0x24) + entry->start - 1u;
}
