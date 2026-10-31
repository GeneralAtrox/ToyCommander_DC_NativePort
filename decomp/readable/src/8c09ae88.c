#include "game.h"

/* IMA-style ADPCM decoder: expands packed 4-bit codes (high nibble first) from param_2 into 16-bit samples at
 * param_3. The predictor, step index and pending low nibble are 16-bit state words at param_5..param_7, so a
 * call can stop and resume in the middle of a byte (param_4 != 0 means the next code starts a new byte). */
void Lib_AdpcmDecode(s32 sample_count, void *code_in, void *samples_out, u32 start_new_byte, void *predictor_state, void *step_index_state, void *low_nibble_state)
{
    u32 param_2 = (u32)(uintptr_t)code_in;
    u32 param_3 = (u32)(uintptr_t)samples_out;
    u32 param_5 = (u32)(uintptr_t)predictor_state;
    u32 param_6 = (u32)(uintptr_t)step_index_state;
    u32 param_7 = (u32)(uintptr_t)low_nibble_state;
    /* The ADPCM tables lie past the end of the declared g_libGripIconPvr array (offset 0x28c). Per code, 4 bytes
     * at nibble_table + code * 4: scale, bias, index change. Step sizes are s16 at +0x40 (89 entries). */
    u8 *nibble_table = g_libGripIconPvr + 0x28c;
    s16 *step_table = (s16 *)(g_libGripIconPvr + 0x2cc);
    u8 *code_in_local = (u8 *)(uintptr_t)param_2;
    u16 *samples_out_local = (u16 *)(uintptr_t)param_3;
    u16 *predictor_state_local = (u16 *)(uintptr_t)param_5;
    u16 *step_index_state_local = (u16 *)(uintptr_t)param_6;
    u16 *low_nibble_state_local = (u16 *)(uintptr_t)param_7;
    u32 need_byte = start_new_byte;
    u32 predictor = (u32)(s32)(s16)*predictor_state_local;
    s32 step_index = (s16)*step_index_state_local;
    s32 low_nibble_offset = (s16)*low_nibble_state_local;
    s32 nibble_offset;
    u8 *code_entry;
    s32 scale;
    s32 bias;
    s32 index_change;
    s32 step;
    s32 diff;
    u32 overflow;

    while (sample_count != 0) {
        if (need_byte != 0) {
            u8 code_byte = *code_in_local;
            code_in_local += 1;
            low_nibble_offset = (code_byte << 2) & 0x3c;
            nibble_offset = (code_byte >> 2) & 0x3c;
            need_byte = 0;
        } else {
            nibble_offset = low_nibble_offset;
            need_byte = 1;
        }

        code_entry = nibble_table + nibble_offset;
        scale = (s8)code_entry[0];
        bias = (s8)code_entry[1];
        index_change = (s8)code_entry[2];
        step = step_table[step_index];

        diff = (scale * step + bias) >> 3;
        predictor += (u32)diff;

        /* Saturate the predictor to the s16 range. */
        overflow = (predictor + 0x8000u) >> 16;
        if (overflow != 0) {
            if ((overflow & 0x8000u) == 0) {
                predictor = 0x7fffu;
            } else {
                predictor = 0xffff8000u;
            }
        }
        *samples_out_local = (u16)predictor;
        samples_out_local += 1;

        step_index += index_change;
        if (step_index < 0) {
            step_index = 0;
        } else if (step_index > 88) {
            step_index = 88;
        }

        sample_count -= 1;
    }

    *predictor_state_local = (u16)predictor;
    *step_index_state_local = (u16)step_index;
    *low_nibble_state_local = (u16)low_nibble_offset;
}
