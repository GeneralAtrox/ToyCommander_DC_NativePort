#include "game.h"

/* Clamps a predicted sample to the signed 16-bit range (same result as the original's carry-bit test). */
static s32 clamp_sample(s32 value)
{
    u32 high_word = ((u32)value + 0x8000u) >> 16;

    if (high_word == 0u) {
        return value;
    }
    if ((s16)(u16)high_word < 0) {
        return -32768;
    }
    return 32767;
}

/* Predicts the next sample of one channel from its 4-byte nibble entry: scale, bias, index change. */
static s32 predict_sample(const u8 *entry, const s16 *steps, s32 predictor, s32 step_index)
{
    s32 scale = (s8)entry[0];
    s32 step = steps[step_index];
    s32 bias = (s8)entry[1];
    s32 delta = (scale * step + bias) >> 3;

    return clamp_sample(predictor + delta);
}

static s32 next_step_index(s32 step_index, s32 change)
{
    s32 index = step_index + change;

    if (index < 0) {
        index = 0;
    } else if (index > 88) {
        index = 88;
    }
    return index;
}

/* ADPCM decoder: each input byte holds two 4-bit codes (high nibble left channel, low nibble right channel),
 * giving one 16-bit sample per channel. The predictor and step index of both channels are read from and written
 * back to the two state words, so a stream can be decoded in pieces. */
void fn_8c09af40(s32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5, u32 param_6)
{
    const u8 *code_table = g_libGripIconPvr + 0x28c;
    const s16 *steps = (const s16 *)(code_table + 0x40);
    const u8 *src = (const u8 *)(uintptr_t)param_2;
    s16 *left_out = (s16 *)(uintptr_t)param_3;
    s16 *right_out = (s16 *)(uintptr_t)param_4;
    s16 *predictor_state = (s16 *)(uintptr_t)param_5;
    s16 *index_state = (s16 *)(uintptr_t)param_6;
    s32 predictor_left = predictor_state[0];
    s32 predictor_right = predictor_state[1];
    s32 index_left = index_state[0];
    s32 index_right = index_state[1];
    u32 byte_count = (u32)param_1;

    do {
        u8 packed = *src;
        const u8 *left_entry;
        const u8 *right_entry;

        src++;
        left_entry = code_table + ((packed >> 4) & 0x0fu) * 4u;
        right_entry = code_table + (packed & 0x0fu) * 4u;

        predictor_left = predict_sample(left_entry, steps, predictor_left, index_left);
        *left_out = (s16)predictor_left;
        left_out++;
        index_left = next_step_index(index_left, (s8)left_entry[2]);

        predictor_right = predict_sample(right_entry, steps, predictor_right, index_right);
        *right_out = (s16)predictor_right;
        right_out++;
        index_right = next_step_index(index_right, (s8)right_entry[2]);
    } while (--byte_count != 0u);

    predictor_state[1] = (s16)predictor_right;
    predictor_state[0] = (s16)predictor_left;
    index_state[1] = (s16)index_right;
    index_state[0] = (s16)index_left;
}
