#include "game.h"

/* Index entries are 12 bytes: byte size at +4, track at +8, flags at +9. */
static u32 Movie_EntryChunks(const u8 *entry, u32 chunkSize)
{
    if (chunkSize == 0) {
        return 1;
    }
    return Shc_DivU32(chunkSize, *(const u32 *)(entry + 4));
}

/* Counts the chunks of the stream's track up to index entry `frame` (or, when frame < 0, over the leading
 * entries with flag 0x2), scales it by the frame multiplier when needed and stores the position. */
s32 Sdk_MovieStreamSeek(void *stream, s32 frame)
{
    u8 *info = *(u8 **)((u8 *)stream + 4);
    u32 chunkSize = *(u32 *)(info + 0x50);
    u32 track = *(u32 *)(info + 4);
    u8 *index = *(u8 **)(info + 0x44);
    u8 *entry = *(u8 **)(index + 0x38);
    u32 position = 0;
    s32 i;

    if (frame >= 0) {
        for (i = 0; i <= frame; i++, entry += 12) {
            if (entry[8] == track) {
                position += Movie_EntryChunks(entry, chunkSize);
            }
        }
        position -= 1;
    } else {
        /* the index's last entry number is at +0x44 */
        for (i = 0; i <= *(s32 *)(index + 0x44); i++, entry += 12) {
            if (entry[8] != track) {
                continue;
            }
            if ((entry[9] & 0x2) == 0) {
                break;
            }
            position += Movie_EntryChunks(entry, chunkSize);
        }
    }

    info = *(u8 **)((u8 *)stream + 4);
    if (*(u32 *)info == 1 && *(u16 *)(info + 0x2c) != 1) {
        position *= *(u16 *)(info + 0x3e);
    }
    *(u32 *)(g_libGripIconPvr + 0x284) = position;
    return (s32)position;
}
