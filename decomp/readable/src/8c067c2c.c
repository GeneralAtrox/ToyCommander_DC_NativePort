#include "game.h"

/* Shifts v like SH4 SHLD: left by count when count >= 0 (count mod 32); when count < 0, logical right by -count
 * (mod 32), and a right shift by a multiple of 32 gives 0. */
static u32 shift_by(u32 v, s32 count)
{
    u32 right;

    if (count >= 0) {
        return v << (count & 31);
    }
    right = (u32)(-count) & 31u;
    if (right == 0) {
        return 0;
    }
    return v >> right;
}

/* Stores a bitfield into *word and returns the field. spec holds the width in bits 0..7 and the position in bits
 * 8..15; the field's top bit goes to bit 31 - pos of the word. The shifts keep the original code's results for
 * widths and positions past 31. */
u32 Shc_BitfieldStore(u32 value, u32 spec, u32 *word)
{
    s32 width = (s32)(spec & 0xffu);
    s32 pos = (s32)((spec >> 8) & 0xffu);
    u32 old = *word;
    u32 top_aligned = shift_by(value, 32 - width);
    u32 mixed = shift_by(old, pos) ^ top_aligned;
    u32 moved = shift_by(shift_by(mixed, width - 32), 32 - width - pos);

    *word = old ^ moved;
    return shift_by(top_aligned, width - 32);
}
