#include "game.h"

/* Reads one code byte from the stream (r10). A code is the byte's value >> 1; an odd byte means the stream
 * continues in the next 8-byte block, picked by the next byte of the block list (r9). */
static s32 read_code(u8 *decoder, u8 **stream, s8 **blocks)
{
    s8 byte = *(s8 *)*stream;

    *stream += 1;
    if ((byte & 1) != 0) {
        u8 *block_base = (u8 *)(uintptr_t)*(u32 *)(decoder + 0x2a4);

        *stream = block_base + (s32)**blocks * 8;
        *blocks += 1;
    }
    return byte >> 1;
}

/* Decodes one signed value from the code stream. A code equal to the decoder's escape byte starts a run: the
 * escapes are counted, then that many following codes are combined with the per-digit multipliers. The low bit
 * of the result is the sign (odd: -1 - value / 2). */
s32 Lib_MovieDecodeValue(void *decoder)
{
    s32 param_1 = (s32)(uintptr_t)decoder;
    u8 *decoder_local = (u8 *)(uintptr_t)(u32)param_1;
    u8 escape;
    u32 *multipliers = (u32 *)(decoder_local + 0x10b8);
    s8 *blocks = (s8 *)(uintptr_t)sh4_r(9);
    u8 *stream = (u8 *)(uintptr_t)sh4_r(10);
    s32 code;
    u32 value;
    s32 half;

    code = read_code(decoder_local, &stream, &blocks);
    escape = *(decoder_local + 0x5d);
    if (escape == (u8)code) {
        u32 count = 0;
        u32 sum = 0;

        do {
            code = read_code(decoder_local, &stream, &blocks);
            count++;
            escape = *(decoder_local + 0x5d);
        } while (escape == (u8)code);

        while (count != 0) {
            count--;
            sum += multipliers[count] * (u8)code;
            code = read_code(decoder_local, &stream, &blocks);
        }
        value = (u8)code + sum;
    } else {
        value = (u8)code;
    }

    half = (s32)value >> 1;
    sh4_set_r(9, (u32)(uintptr_t)blocks);
    sh4_set_r(10, (u32)(uintptr_t)stream);
    if ((value & 1) != 0) {
        return ~half;
    }
    return half;
}
