#include "game.h"

/* CR and LF bytes are stripped from the end of a record's text. */
static int is_line_break(char c)
{
    return c == 0x0a || c == 0x0d;
}

/* The loader proper; TextTable_Load wraps it and keeps the caller's registers r8..r13. */
static u32 text_table_load_body(const char *path, char **buf, const char **table, u32 buf_size, s32 max_entries)
{
    char *text;
    char *cur;
    char *next;
    char *header_end;
    u32 file_size;
    s32 index;

    if (path == 0 || path[0] == 0 || buf == 0 || table == 0 || buf_size == 0 || max_entries == 0)
        return 0;

    text = *buf;
    if (text == 0) {
        sh4_set_r(8, buf_size);
        sh4_set_r(10, (u32)(uintptr_t)buf);
        sh4_set_r(12, (u32)(uintptr_t)path);
        text = Mem_AllocAligned(buf_size);
        if (text == 0)
            return 0;
        *buf = text;
    }

    sh4_set_r(8, buf_size);
    sh4_set_r(10, (u32)(uintptr_t)buf);
    sh4_set_r(11, (u32)(uintptr_t)text);
    sh4_set_r(12, (u32)(uintptr_t)path);
    sh4_set_r(13, (u32)(uintptr_t)text);
    Mem_Zero(text, buf_size);
    Mem_Zero(table, (u32)max_entries << 2);

    file_size = File_GetSize(path);
    if (file_size == 0 || file_size > buf_size)
        return 0;

    sh4_set_r(10, file_size);
    if (File_Load(path, text) != file_size)
        return 0;

    header_end = text + 3;
    cur = text;
    for (;;) {
        if ((u8)*cur == 0xa3) {
            *cur = 0;
            next = cur + 1;
            if ((u8)*next == 0xa3)
                return 1;
            if ((u8)cur[4] != 0x3a)
                return 0;

            /* Past the first header, drop the line break that ends the previous record. */
            if (next > header_end) {
                if (is_line_break(next[-2]))
                    next[-2] = 0;
                if (is_line_break(next[-3]))
                    next[-3] = 0;
            }

            cur[4] = 0;
            sh4_set_r(9, 0xa3);
            sh4_set_r(10, (u32)(uintptr_t)&g_textTableLastIndex);
            sh4_set_r(12, 0);
            sh4_set_r(13, (u32)(uintptr_t)next);
            index = atoi(next);
            g_textTableLastIndex = index;
            if (index < 0 || index >= max_entries)
                return 0;
            table[index] = cur + 5;
            cur = cur + 5;
        }
        cur = cur + 1;
        if ((u32)(cur - text) >= buf_size)
            return 1;
    }
}

/* Loads a text file into *buf and indexes its records in table. A record is a 0xa3 byte, a 3-digit index, ':' and
 * the text; the next 0xa3 ends it, and 0xa3 0xa3 ends the file. Returns 1 when the whole file was indexed. */
u32 TextTable_Load(const char *path, char **buf, const char **table, u32 buf_size, s32 max_entries)
{
    u32 saved[6];
    u32 i;
    u32 result;

    for (i = 0; i < 6; i++)
        saved[i] = sh4_r(8 + i);
    result = text_table_load_body(path, buf, table, buf_size, max_entries);
    for (i = 0; i < 6; i++)
        sh4_set_r(8 + i, saved[i]);
    return result;
}
