#include "game.h"

/* Byte offset of the step-table row for a code's low nibble (rows are 4 bytes). */
static s32 low_nibble_entry(s32 code)
{
    return (code & 0xf) * 4;
}

/* Byte offset of the step-table row for a code's high nibble. */
static s32 high_nibble_entry(s32 code)
{
    return (code & 0xf0) >> 2;
}

static s32 clamp_step_index(s32 index)
{
    if (index < 0) {
        return 0;
    }
    if (index > 0x58) {
        return 0x58;
    }
    return index;
}

/* The coefficient (s16 at table + 0x40 + 2 * index) times the row's first byte, plus its second byte, over 8. */
static s32 predictor_delta(const u8 *step_table, s32 entry, s32 index)
{
    s32 coef = *(const s16 *)(step_table + (index * 2 + 0x40));
    s32 first = (s8)step_table[entry];
    s32 second = (s8)step_table[entry + 1];

    return (coef * first + second) >> 3;
}

/* Feeds one code to a channel: its predictor moves by the delta, its step index by the row's third byte. */
static void channel_update(const u8 *step_table, s32 entry, s32 *index, u32 *pred)
{
    s32 delta = predictor_delta(step_table, entry, *index);
    s32 step = (s8)step_table[entry + 2];

    *pred += (u32)delta;
    *index = clamp_step_index(*index + step);
}

/* Average of two predictors, truncated to 16 bits and sign-extended. */
static u32 average_s16(u32 x, u32 y)
{
    return (u32)(s32)(s16)(u16)((x + y) >> 1);
}

/* Decodes count pairs of 16-bit samples from packed 4-bit codes. The predictors, step indices, last code byte,
 * saved value and source position are read from the caller's words and written back when done. */
s32 Lib_MovieAudioDecodeNibbles(s32 pairCount, void *codes, void *outLeft, void *outRight, void *predPair, void *indexPair, void *lastCodeWord, s32 needCode, u32 tick, void *srcPos, void *savedWord)
{
    u32 param_2 = (u32)(uintptr_t)codes;
    u32 param_3 = (u32)(uintptr_t)outLeft;
    u32 param_4 = (u32)(uintptr_t)outRight;
    u32 param_5 = (u32)(uintptr_t)predPair;
    u32 param_6 = (u32)(uintptr_t)indexPair;
    u32 param_7 = (u32)(uintptr_t)lastCodeWord;
    u32 param_10 = (u32)(uintptr_t)srcPos;
    u32 param_11 = (u32)(uintptr_t)savedWord;
    const u8 *step_table = (const u8 *)g_libGripIconPvr + 0x28c;
    s16 *pred_pair = (s16 *)(uintptr_t)param_5;
    s16 *index_pair = (s16 *)(uintptr_t)param_6;
    s16 *last_code_word = (s16 *)(uintptr_t)param_7;
    s16 *saved_word = (s16 *)(uintptr_t)param_11;
    u32 *src_word = (u32 *)(uintptr_t)param_10;
    s8 *src = (s8 *)(uintptr_t)param_2;
    u16 *out_first = (u16 *)(uintptr_t)param_3;
    u16 *out_second = (u16 *)(uintptr_t)param_4;
    s32 count = pairCount;
    s32 flag = needCode;
    u32 pred_a = (u32)(s32)pred_pair[0];
    u32 pred_b = (u32)(s32)pred_pair[1];
    s32 index_a = index_pair[0];
    s32 index_b = index_pair[1];
    s32 last_code = last_code_word[0];
    u32 prev_b = (u32)(s32)saved_word[0];
    u32 side;

    do {
        side = prev_b;
        if (flag != 0) {
            /* Read the next code byte: low nibble for channel a, high nibble for channel b. */
            last_code = *src;
            src++;
            channel_update(step_table, low_nibble_entry(last_code), &index_a, &pred_a);
            if ((tick & 1u) != 0u) {
                flag = 0;
            } else {
                channel_update(step_table, high_nibble_entry(last_code), &index_b, &pred_b);
                side = average_s16(prev_b, pred_b);
            }
        } else {
            /* The held code byte's high nibble for channel a; the next byte's low nibble for channel b. */
            channel_update(step_table, high_nibble_entry(last_code), &index_a, &pred_a);
            if ((tick & 1u) != 0u) {
                flag = 1;
            } else {
                last_code = *src;
                src++;
                channel_update(step_table, low_nibble_entry(last_code), &index_b, &pred_b);
                side = average_s16(prev_b, pred_b);
            }
        }

        *out_first = (u16)(pred_a + side);
        out_first++;
        *out_second = (u16)(pred_a - side);
        out_second++;

        prev_b = pred_b;
        count--;
        tick++;
    } while (count != 0);

    pred_pair[1] = (s16)pred_b;
    pred_pair[0] = (s16)pred_a;
    index_pair[1] = (s16)index_b;
    index_pair[0] = (s16)index_a;
    *last_code_word = (s16)last_code;
    *src_word = (u32)(uintptr_t)src;
    *saved_word = (s16)prev_b;
    return flag;
}
