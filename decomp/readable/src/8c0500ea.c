#include "game.h"

/* Output layout: out[0] is written by Anim_GetBlockData, out[1] is the flags word (bit 0 set by a
 * flags record). Entries start at out[2]: entry 0 is the header, entries 1..node_count are the records.
 * Each entry is 6 words: a vec3, four shorts, then a scale float. */

static u32 *anim_entry(u32 *out, u32 index)
{
    return out + 2u + 6u * index;
}

static void copy_entry(u32 *dst, const u32 *src)
{
    u32 i;

    for (i = 0u; i < 6u; i++) {
        dst[i] = src[i];
    }
}

/* Fills one packed entry. The flags say which fields are constant instead of being read from the stream:
 * 1 = shorts zeroed (the fourth short is left alone), 2 = vec zeroed, 4 = scale 1.0. */
static u32 *unpack_entry(u32 *entry, u32 *cursor, u32 flags)
{
    u16 *shorts = (u16 *)(entry + 3);
    u32 i;

    if ((flags & 1u) != 0u) {
        shorts[0] = 0u;
        shorts[1] = 0u;
        shorts[2] = 0u;
    } else {
        for (i = 0u; i < 4u; i++) {
            shorts[i] = ((u16 *)cursor)[i];
        }
        cursor += 2;
    }

    if ((flags & 2u) != 0u) {
        entry[0] = 0u;
        entry[1] = 0u;
        entry[2] = 0u;
    } else {
        for (i = 0u; i < 3u; i++) {
            entry[i] = cursor[i];
        }
        cursor += 3;
    }

    if ((flags & 4u) != 0u) {
        *(f32 *)(entry + 5) = 1.0f;
    } else {
        entry[5] = cursor[0];
        cursor += 1;
    }

    return cursor;
}

u32 Anim_ReadFrame(AnimFile *anim, u32 index, AnimFrame *out)
{
    s32 param_3 = index;
    s32 param_4 = (s32)(uintptr_t)out;
    u32 *out_local = (u32 *)(uintptr_t)(u32)param_4;
    u32 result = (u32)param_3 + 1u;
    u32 size = 0u;
    u32 *cursor;
    u32 *end;
    u32 *type_word;
    u32 type;
    u32 nibbles = 0u;
    u32 i;
    u32 j;
    s32 record_size;

    cursor = (u32 *)Anim_GetBlockData(anim, (u32)param_3, &size, out_local, out_local + 1);
    end = (u32 *)((u8 *)cursor + size);
    out_local[1] = 0u;

    while (cursor < end) {
        type_word = cursor;
        type = cursor[0];
        cursor++;

        if (type == ANIM_REC_POSE) {
            copy_entry(anim_entry(out_local, 0u), cursor);
            cursor += 6;
            for (i = 0u; i < anim->node_count; i++) {
                copy_entry(anim_entry(out_local, i + 1u), cursor);
                cursor += 6;
            }
        } else if (type == ANIM_REC_BITS) {
            /* One nibble of flags per entry, eight entries per stream word. */
            for (j = 0u; j < anim->node_count + 1u; j++) {
                if ((j & 7u) == 0u) {
                    nibbles = cursor[0];
                    cursor++;
                }
                cursor = unpack_entry(anim_entry(out_local, j), cursor, (nibbles >> (4u * (j & 7u))) & 7u);
            }
        } else if (type == ANIM_REC_FLAGS) {
            result = cursor[0];
            cursor++;
            out_local[1] |= 1u;
        } else {
            record_size = Anim_RecordSize((s32)type);
            cursor = (u32 *)((u8 *)type_word + record_size);
        }
    }

    return result;
}
