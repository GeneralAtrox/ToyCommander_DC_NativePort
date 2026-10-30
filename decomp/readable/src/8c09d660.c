#include "game.h"

/* Returns the delta of the next code byte of a stream (the byte's signed value halved). A code with bit 0 set
 * also moves the stream to the 8-byte record that the next byte of picks selects. */
static s32 ReadCodeDelta(u8 *state, u8 **codes, s8 **picks)
{
    s8 code;

    code = (s8)**codes;
    *codes += 1;
    if ((code & 1) != 0) {
        *codes = *(u8 **)state + 8 * (s32)**picks;
        *picks += 1;
    }
    return code >> 1;
}

/* Skips the entries after the header whose slot value is key, and stops at the first entry with bit 0 set or
 * a different slot value. The stop entry and its value are kept at state + 4 and state + 0x10; the run of
 * colour words that follows is written from the input words, and the handler at state + 0x10 is then called. */
void fn_8c09d660(u32 param_1, s32 param_2)
{
    typedef void (*HandlerFn)(u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);

    u8 *state;
    u8 *head;
    u8 *entry;
    u8 *slot_table;
    u32 *delta_table;
    u8 *codes;
    s8 *picks;
    u32 *input;
    u32 *output;
    u32 pair_sum;
    u32 single_sum;
    u32 total;
    u32 count;
    u32 found;
    u32 key;
    u32 colour;
    u32 word;
    s32 delta_a;
    s32 delta_b;
    s32 delta_c;
    s16 tag;
    u32 target;
    HandlerFn handler;

    state = (u8 *)(uintptr_t)param_1;
    key = (u32)param_2;
    delta_table = (u32 *)(uintptr_t)sh4_r(8);
    picks = (s8 *)(uintptr_t)sh4_r(9);
    codes = (u8 *)(uintptr_t)sh4_r(10);
    single_sum = sh4_r(11);
    pair_sum = sh4_r(12);
    input = (u32 *)(uintptr_t)sh4_r(13);
    output = (u32 *)(uintptr_t)sh4_r(14);

    head = *(u8 **)(state + 4);
    total = head[2];
    slot_table = *(u8 **)(state + 8);
    if ((*(s16 *)head & 1) != 0) {
        input = (u32 *)((u8 *)output + *(u32 *)(head + 4));
    }

    entry = head;
    for (;;) {
        entry += 8;
        tag = *(s16 *)entry;
        found = *(u32 *)(slot_table + (tag >> 1));
        if ((tag & 1) != 0 || found != key) {
            break;
        }
        total += entry[2];
    }
    *(u8 **)(state + 4) = entry;
    *(u32 *)(state + 0x10) = found;
    count = total >> 1;

    do {
        delta_a = ReadCodeDelta(state, &codes, &picks);
        pair_sum += delta_table[delta_a - 128];
        delta_b = ReadCodeDelta(state, &codes, &picks);
        pair_sum += delta_table[delta_b - 128] << 16;
        delta_c = ReadCodeDelta(state, &codes, &picks);
        word = input[0];
        single_sum += delta_table[delta_c];
        /* bits 8..15 of the input word also go to the alpha byte */
        colour = (word & COLOR_RGB_MASK) + ((word & 0x0000ff00u) << 16) + pair_sum + single_sum;
        output[0] = colour;
        output[1] = colour;
        output[2] = colour;
        output[3] = colour;
        output += 4;
        input += 4;
    } while (--count != 0);

    target = *(u32 *)(state + 0x10);
    sh4_set_r(9, (u32)(uintptr_t)picks);
    sh4_set_r(10, (u32)(uintptr_t)codes);
    sh4_set_r(11, single_sum);
    sh4_set_r(12, pair_sum);
    sh4_set_r(13, (u32)(uintptr_t)input);
    sh4_set_r(14, (u32)(uintptr_t)output);

    handler = (HandlerFn)(uintptr_t)target;
    handler(param_1, count, target, COLOR_RGB_MASK, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
}
