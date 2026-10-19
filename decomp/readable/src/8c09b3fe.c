#include "game.h"

/* The decoder state has no declared struct; its words are reached by offset:
 * 0x0004 flags word (Shc_BitfieldStore), 0x1044 data cursor, 0x10f8 4-byte key,
 * 0x10fc key index, 0x1110 header version. */

/* Reads the next data byte, decrypted with the 4-byte key. */
static u8 read_byte(u8 *state)
{
    u8 **cursor = (u8 **)(state + 0x1044);
    u32 *key_index = (u32 *)(state + 0x10fc);
    u8 *data = *cursor;
    u32 index = *key_index;

    *cursor = data + 1;
    *key_index = index + 1u;
    return (u8)(*data ^ state[0x10f8 + (index & 3u)]);
}

/* Skips count data bytes, keeping the key index in step. */
static void skip_bytes(u8 *state, u32 count)
{
    u8 **cursor = (u8 **)(state + 0x1044);
    u32 *key_index = (u32 *)(state + 0x10fc);
    u32 i;

    for (i = 0u; i < count; i++) {
        *cursor += 1;
        *key_index += 1u;
    }
}

/* Identifies the header signature (setting the version 0..4) and reads the header fields. */
u32 fn_8c09b3fe(s32 param_1)
{
    u8 *state = (u8 *)(uintptr_t)(u32)param_1;
    u32 *flags = (u32 *)(state + 0x04);
    s32 found;
    u32 value;
    u8 byte;

    found = (s32)fn_8c09b3b0(param_1, (s32)0xa0000108u);
    if (found >= 0) {
        state[0x1110] = 0;
    } else {
        found = (s32)fn_8c09b3b0(param_1, (s32)0xa000010cu);
        if (found >= 0) {
            state[0x1110] = 1;
        } else {
            found = (s32)fn_8c09b3b0(param_1, (s32)0xa0000110u);
            if (found >= 0) {
                state[0x1110] = 2;
            } else {
                found = (s32)fn_8c09b3b0(param_1, (s32)0xa0000111u);
                if (found >= 0) {
                    state[0x1110] = 3;
                } else {
                    found = (s32)fn_8c09b3b0(param_1, (s32)0xa0000115u);
                    if (found < 0) {
                        return 0xffffffffu;
                    }
                    state[0x1110] = 4;
                }
            }
        }
    }

    /* Versions before 4 are not encrypted: clear the key. */
    if (state[0x1110] < 4) {
        *(u32 *)(state + 0x10f8) = 0u;
    }

    if (found == 0) {
        return 0u;
    }

    value = (u32)fn_8c09b366(param_1);
    *(u16 *)(state + 0x50) = (u16)value;
    *(u16 *)(state + 0x16) = (u16)value;
    *(u16 *)(state + 0x0e) = (u16)value;

    value = (u32)fn_8c09b366(param_1);
    *(u16 *)(state + 0x52) = (u16)value;
    *(u16 *)(state + 0x14) = (u16)value;
    *(u16 *)(state + 0x0c) = (u16)value;

    state[0x58] = read_byte(state);
    state[0x59] = read_byte(state);

    value = (u32)fn_8c09b366(param_1);
    *(u16 *)(state + 0x5a) = (u16)value;

    byte = read_byte(state);
    state[0x5c] = byte;
    Shc_BitfieldStore(byte != 1 ? 1u : 0u, 0x401u, flags);

    state[0x07] |= 1;
    state[0x07] |= 2;

    if (state[0x1110] != 4) {
        return 0u;
    }

    value = (u32)fn_8c09b366(param_1);
    *(u16 *)(state + 0x1104) = (u16)value;
    state[0x1106] = read_byte(state);
    Shc_BitfieldStore(*(u16 *)(state + 0x1104) != 1 ? 1u : 0u, 0x601u, flags);
    skip_bytes(state, state[0x1106]);

    state[0x1107] = read_byte(state);
    Shc_BitfieldStore(state[0x1107] & 1u, 0x701u, flags);
    if ((state[0x1107] & 2u) == 0u) {
        state[0x07] |= 1;
    }

    state[0x1108] = read_byte(state);
    skip_bytes(state, state[0x1108]);

    *(u32 *)(state + 0x110c) = (u32)fn_8c09b2ce(param_1);
    return 0u;
}
