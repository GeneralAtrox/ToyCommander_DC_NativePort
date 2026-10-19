#include "game.h"

/* One 12-byte record of a movie stream's frame index. */
typedef struct StreamFrameEntry {
    u32 unknown_00;
    u32 unknown_04;
    u8 track;               /* 0x08: track the frame belongs to */
    u8 flags;               /* 0x09 */
    u16 unknown_0a;
} StreamFrameEntry;

/* Returns the flags of a frame of a movie stream: with track != 0 frame is an index into the whole frame table,
 * otherwise it counts only the frames of the stream's current track. Returns -1 for a frame outside the table
 * and -2 when the current track has no such frame. */
u32 Sdk_MovieStreamFrameFlags(void *stream, s32 track, s32 frame)
{
    u8 *source = *(u8 **)((u8 *)stream + 4);
    u8 *index = *(u8 **)(source + 0x44);
    s32 count;
    s32 i;
    const StreamFrameEntry *entries;

    if (frame < 0) {
        return 0xffffffffu;
    }
    count = *(s32 *)(index + 0x44);
    if (frame >= count) {
        return 0xffffffffu;
    }
    entries = *(const StreamFrameEntry **)(index + 0x38);
    if (track != 0) {
        i = frame;
    } else {
        u32 current = *(u32 *)(source + 4);
        for (i = 0; i < count; i++) {
            if (entries[i].track == current) {
                frame--;
                if (frame < 0) {
                    break;
                }
            }
        }
    }
    if (i >= count) {
        return 0xfffffffeu;
    }
    return entries[i].flags;
}
