#include "game.h"

/* Reads the next tag from the movie stream and checks it against expectedTag_val.
   On a match the decoder's field at 0x10fc is cleared and the next tag is read and
   returned. On a mismatch the counter at 0x1044 is decremented by one word and -1
   is returned. */
s32 Stream_ExpectTag(s32 decoder_addr, s32 expectedTag_val)
{
    u8 *decoder;
    u32 tag;

    tag = Lib_MovieReadBigEndianU32(decoder_addr);
    decoder = (u8 *)(uintptr_t)decoder_addr;
    if (tag != (u32)expectedTag_val) {
        *(u32 *)(decoder + 0x1044) -= 4u;
        return -1;
    }

    *(u32 *)(decoder + 0x10fc) = 0u;
    return (s32)Lib_MovieReadBigEndianU32(decoder_addr);
}
