#include "game.h"

/* Reads `size` bytes of 16-byte cue records from the movie stream and converts every record whose
 * first character is a digit into a 12-byte entry at `out`. Records the entry count, the longest
 * duration and the 2 KB-rounded average duration in the player. */
void Lib_MovieLoadCueTable(void *player, void *table, s32 size)
{
    u32 param_1 = (u32)(uintptr_t)player;
    u32 param_2 = (u32)(uintptr_t)table;
    u8 *player_local = (u8 *)(uintptr_t)param_1;
    u8 *out = (u8 *)(uintptr_t)param_2;
    s32 remaining = size;
    s32 chunk_max = 0x10000;
    u8 *buffer;
    s32 allocated = 0;
    u32 total = 0;
    u8 *stream_info;
    s32 divisor;
    u32 mode;

    *(u32 *)(player_local + 0x44) = 0;
    *(u32 *)(player_local + 0x50) = 0;
    *(u8 **)(player_local + 0x38) = out;

    mode = *(u32 *)(player_local + 0x10);
    if (mode == 5 || mode == 7) {
        return;
    }

    /* Small tables are read in place after the first entry; big ones through a temporary buffer. */
    buffer = out + 12;
    if (remaining > chunk_max) {
        for (;;) {
            chunk_max >>= 1;
            if (chunk_max <= 0) {
                return;
            }
            buffer = (u8 *)Mem_Alloc((u32)chunk_max);
            if (buffer != NULL) {
                break;
            }
        }
        allocated = 1;
    }

    while (remaining > 0) {
        s32 want = remaining > chunk_max ? chunk_max : remaining;
        u8 *record;
        u32 got;
        s32 count;
        s32 i;

        stream_info = *(u8 **)player_local;
        got = (u32)Lib_MovieReadStream((void *)(uintptr_t)*(u32 *)(stream_info + 0x6c), (void *)buffer, want);
        if (got != (u32)want && !((s32)got >= 0 && (got & 0xf) == 0)) {
            if (allocated) {
                Mem_Free(buffer);
            }
            return;
        }

        mode = *(u32 *)(player_local + 0x10);
        if (mode == 6 || mode == 7) {
            stream_info = *(u8 **)player_local;
            Lib_MovieDrainStream(*(void **)(stream_info + 0x6c), 1);
        }

        count = (s32)(got >> 4);
        remaining -= (s32)got;
        record = buffer;
        for (i = 0; i < count; i++) {
            u32 code = *(u32 *)record;
            u32 ch = code & 0xff;
            if (ch >= '0' && ch <= '9') {
                u32 duration;
                *(u32 *)(out + 0) = *(u32 *)(record + 8);
                *(u32 *)(out + 4) = *(u32 *)(record + 0xc);
                out[9] = (*(u32 *)(record + 4) & 0x10) != 0 ? 8 : 0;
                duration = *(u32 *)(out + 4);
                if (duration > *(u32 *)(player_local + 0x50)) {
                    *(u32 *)(player_local + 0x50) = duration;
                }
                /* two decimal digits: first char tens, second char units */
                code = *(u32 *)record;
                out[8] = (u8)((code - '0') * 10 + ((code >> 8) - '0'));
                total += duration;
                out += 12;
            }
            record += 16;
        }
    }

    stream_info = *(u8 **)player_local;
    divisor = *(s32 *)(stream_info + 0x68);
    if (divisor == 0) {
        divisor = 1;
    }

    *(u32 *)(player_local + 0x44) = Shc_DivU32(12, (u32)(out - *(u8 **)(player_local + 0x38)));

    if (allocated) {
        Mem_Free(buffer);
    }

    {
        s32 average = Shc_DivS32(divisor, (s32)total);
        s32 rounded = ((average + 2047) >> 11) << 11;
        *(s32 *)(player_local + 0x54) = rounded;
        *(s32 *)(player_local + 0x58) = rounded;
        *(u32 *)(player_local + 0x5c) = 0;
    }
}
