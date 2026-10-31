#include "game.h"

/* A five-word table among the movie module's data, at a byte offset from g_moviePendingCommand. */
static const u32 *movie_table(u32 offset)
{
    return (const u32 *)((const u8 *)&g_moviePendingCommand + offset);
}

/* Stores five words in a column of the destination (one word every 0x20 bytes); no table stores zeros. */
static void store_column(u8 *column, const u32 *words)
{
    u32 i;

    for (i = 0; i < 5; i++) {
        *(u32 *)(column + i * 0x20) = words != NULL ? words[i] : 0;
    }
}

/* Fills two five-word columns of the descriptor's destination: the first from a table chosen by the word at
 * 0x14, the second (at the column given by the s16 at 0x1c) from a table chosen by the word at 0x18, combined
 * with a second table when Lib_RecordGetStatus(param_r4) is nonzero. Returns -1 without a descriptor, else 0. */
u32 Lib_MovieFillOutputColumns(void *descriptor, u32 combine)
{
    u32 param_r4 = (u32)(uintptr_t)descriptor;
    s32 param_1 = combine;
    const u8 *desc;
    u8 *dest;
    const u32 *table;
    u32 frame[6] = {0};
    u32 *words;
    s32 column;

    if (param_1 == 0) {
        return 0xffffffffu;
    }
    desc = (const u8 *)(uintptr_t)(u32)param_1;
    words = &frame[1];

    dest = (u8 *)(uintptr_t)*(const u32 *)(desc + 4);
    frame[0] = (u32)Lib_RecordGetStatus((void *)(uintptr_t)((s32)param_r4));
    Lib_CopyRecord((void *)words, (void *)movie_table(0x12c));

    table = NULL;
    switch (*(const u32 *)(desc + 0x14)) {
    case 3:
        table = movie_table(0x28);
        break;
    case 0xc:
        table = movie_table(0x3c);
        break;
    case 2:
        table = movie_table(0x50);
        break;
    case 7:
        table = movie_table(0x64);
        break;
    case 8:
        table = movie_table(0x8c);
        break;
    case 9:
        table = movie_table(0xa0);
        break;
    case 0xe:
        table = movie_table(0xb4);
        break;
    default:
        break;
    }
    store_column(dest, table);

    column = *(const s16 *)(desc + 0x1c);
    dest += column * 2;

    /* An unknown kind keeps the previous table. */
    switch (*(const u32 *)(desc + 0x18)) {
    case 0:
        table = movie_table(0xf0);
        break;
    case 3:
        table = movie_table(0xc8);
        break;
    case 5:
        table = movie_table(0xdc);
        break;
    default:
        break;
    }

    if (frame[0] == 0) {
        Lib_CopyRecord((void *)words, (void *)table);
    } else {
        Lib_MaskOr((void *)table, (void *)movie_table(0x104), (void *)words);
    }
    store_column(dest, words);

    return 0;
}
