#include "game.h"

/* Record types that fn sees several times in a row: after such a record the walk steps over it by its size. */
static int Anim_IsStackedRecordType(u32 type)
{
    return type == ANIM_REC_202 || type == ANIM_REC_200 || type == ANIM_REC_203 || type == ANIM_REC_FLAGS;
}

/* Calls fn for each record of each block of an anim file. A block starts with a 12-byte header whose first word
 * is the block's size in bytes; its records follow the header. */
void Anim_ForEachRecord(AnimFile *anim, AnimRecordFn fn, void *ctx)
{
    u32 block_index;
    u8 *block = (u8 *)(anim + 1);
    u8 *block_end;
    u8 *record;
    u32 type;

    for (block_index = 0; block_index < anim->block_count; block_index++) {
        block_end = block + *(u32 *)block;
        record = block + 12;

        for (;;) {
            fn(anim, block_index, (const u32 *)record, ctx);

            type = *(u32 *)record;
            if (!Anim_IsStackedRecordType(type)) {
                break;
            }
            record += Anim_RecordSize((s32)type);
            if (record >= block_end) {
                break;
            }
        }

        block = block_end;
    }
}
