#include "game.h"

/* LZ decoder for HQR entries. Each flag byte holds 8 tokens, lowest bit first: a set bit is a literal byte, a clear
   bit is a back-reference of (low nibble + min_len) bytes at distance ((high_byte << 8) | low_byte) >> 4 + 1.
   Distance 0 repeats the byte just before dst. Stops once size bytes have been produced. */
void Hqr_Expand(u8 *dst, const u8 *src, s32 size, s32 min_len)
{
    u32 remain = (u32)size;
    u32 flag_byte;
    u32 bits_left;
    u32 is_literal;
    u32 low_byte;
    u32 high_byte;
    u32 count;
    u32 distance;
    u8 value;
    u8 *from;
    u8 *end;
    u8 *fill;

    if ((s32)remain <= 0) {
        return;
    }

    bits_left = 8;
    flag_byte = *src;
    src++;

    for (;;) {
        is_literal = flag_byte & 1;
        flag_byte >>= 1;
        low_byte = *src;
        src++;

        if (is_literal != 0) {
            *dst = (u8)low_byte;
            dst++;
            remain--;
        } else {
            high_byte = *src;
            src++;
            count = (low_byte & 0xf) + (u32)min_len;
            distance = ((high_byte << 8) | low_byte) >> 4;
            remain -= count;

            if (distance != 0) {
                /* Byte-by-byte forward copy, so overlapping runs repeat the pattern. */
                from = dst - distance - 1;
                do {
                    value = *from;
                    from++;
                    count--;
                    *dst = value;
                    dst++;
                } while (count != 0);
            } else {
                value = dst[-1];
                end = dst + count;
                fill = end;
                do {
                    count--;
                    fill--;
                    *fill = value;
                } while (count != 0);
                dst = end;
            }
        }

        if ((s32)remain <= 0) {
            return;
        }

        bits_left--;
        if (bits_left == 0) {
            bits_left = 8;
            flag_byte = *src;
            src++;
        }
    }
}
