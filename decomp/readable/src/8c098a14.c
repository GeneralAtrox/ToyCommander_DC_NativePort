#include "game.h"

/* The words of the movie reader this function services. */
typedef struct MovieReaderRate {
    u8 unknown_00[0x6c];
    s32 window;              /* 0x6c: reads averaged */
    u32 unknown_70;
    s32 read_count;          /* 0x74 */
    s32 history_index;       /* 0x78 */
    s32 history[30];         /* 0x7c: bytes of the last reads */
    u8 unknown_f4[0x78];
    s32 history_total;       /* 0x16c: sum of history */
    s32 pending;             /* 0x170: bytes owed to the stream */
    s32 pending_max;         /* 0x174: 0 disables the rate control */
    s32 service_count;       /* 0x178 */
    s32 paused;              /* 0x17c */
} MovieReaderRate;

enum {
    MOVIE_HISTORY_MAX = 30,
    MOVIE_RATE_BUDGET = 0x4b000
};

/* Services the movie reader: reads (read_mode > 0: that many bytes directly), then keeps
 * a running average of the reads and reads ahead whole sectors to hold the stream rate.
 * timeout -2 means unlimited services; otherwise at most timeout calls are served. */
s32 Sdk_MovieReaderService(void *reader, s32 read_mode, s32 timeout)
{
    MovieReaderRate *rate = (MovieReaderRate *)reader;
    s32 read;
    s32 extra = 0;

    if (timeout != -2) {
        if (rate->service_count >= timeout) {
            return 0;
        }
        rate->service_count++;
    }

    if (read_mode > 0) {
        return (s32)fn_8c098388((u32)(uintptr_t)reader, (u32)read_mode);
    }

    read = (s32)fn_8c098388((u32)(uintptr_t)reader, 0u);
    if (read < 0) {
        return read;
    }
    if (rate->pending_max == 0 || rate->paused != 0) {
        return read;
    }

    rate->history_total -= rate->history[rate->history_index];
    rate->history[rate->history_index] = read;
    rate->history_total += read;
    rate->history_index++;
    if (rate->history_index >= rate->window) {
        rate->history_index = 0;
    }
    if (rate->history_index >= MOVIE_HISTORY_MAX) {
        rate->history_index = 0;
    }

    rate->read_count++;
    if (rate->read_count > rate->window) {
        rate->pending += Shc_DivS32(rate->window, MOVIE_RATE_BUDGET - rate->history_total);
        if (rate->pending > rate->pending_max) {
            rate->pending = rate->pending_max;
        }
        if (rate->pending > FS_SECTOR_SIZE) {
            u32 sectors = (u32)rate->pending & ~(u32)(FS_SECTOR_SIZE - 1);
            extra = (s32)fn_8c098388((u32)(uintptr_t)reader, sectors);
            if (extra < 0) {
                return extra;
            }
            rate->pending -= extra;
        }
    }

    return read + extra;
}
