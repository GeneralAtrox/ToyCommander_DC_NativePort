#include "game.h"

/* Nonzero when the character at p is in the delimiter set (the character is sign-extended, as the original does). */
static s32 is_delim(const char *delimSet, const char *p)
{
    return strchr(delimSet, (s32)(signed char)*p) != NULL;
}

/* Raises list->max_len to the length of tokens[index]. */
static void update_max_len(LibTokenList *list, char **tokens, s32 index)
{
    if (list->max_len <= strlen(tokens[index])) {
        list->max_len = strlen(tokens[index]);
    }
}

/* Splits text at the characters of delims (g_strTokenDelims when NULL). Tokens longer than maxTokens characters
 * are cut into pieces of that size (maxTokens <= 0: no limit). Returns NULL when text is empty or memory runs out. */
LibTokenList *Lib_TokenListCreate(const char *text, const char *delims, s32 maxTokens)
{
    LibTokenList *list;
    char *buffer;
    char **tokens;
    const char *delimSet;
    const char *end;
    const char *cursor;
    char *writePos;
    s32 len = 0;
    s32 run = 0;
    s32 tokenChars = 0;
    s32 tokenIndex = 0;
    u32 bufSize;

    list = (LibTokenList *)Mem_AllocAligned(0x10u);
    if (list == NULL) {
        return NULL;
    }

    if (text != NULL) {
        len = (s32)strlen(text);
    }
    if (len <= 0) {
        Mem_FreeAligned(list);
        return NULL;
    }

    bufSize = (u32)len + 1u;
    if (maxTokens > 0) {
        bufSize += (u32)Shc_DivS32(maxTokens, len);
    }
    buffer = (char *)Mem_AllocAligned(bufSize);
    list->unknown_00 = (u32)(uintptr_t)buffer;
    if (buffer == NULL) {
        Mem_FreeAligned(list);
        return NULL;
    }

    list->count = 1;
    delimSet = delims;
    if (delimSet == NULL) {
        delimSet = g_strTokenDelims;
    }
    end = text + len;

    /* First pass: count the tokens. */
    cursor = text;
    while (cursor < end) {
        if (!is_delim(delimSet, cursor) && (maxTokens <= 0 || run < maxTokens)) {
            run++;
            cursor++;
            continue;
        }
        run = 0;
        if (cursor < end && is_delim(delimSet, cursor)) {
            do {
                cursor++;
            } while (cursor < end && is_delim(delimSet, cursor));
        }
        if (cursor < end && *cursor != '\0') {
            list->count++;
        }
    }

    tokens = (char **)Mem_AllocAligned((u32)list->count << 2);
    list->tokens = tokens;
    if (tokens == NULL) {
        Mem_FreeAligned(buffer);
        Mem_FreeAligned(list);
        return NULL;
    }

    /* Second pass: copy the characters and record where each token starts. */
    tokens[0] = buffer;
    list->max_len = 0;
    cursor = text;
    tokenChars = 0;
    tokenIndex = 1;
    writePos = buffer;
    while (cursor < end && tokenIndex <= list->count) {
        if (!is_delim(delimSet, cursor) && (maxTokens <= 0 || tokenChars < maxTokens)) {
            *writePos = *cursor;
            writePos++;
            cursor++;
            tokenChars++;
            continue;
        }
        tokenChars = 0;
        *writePos = '\0';
        writePos++;
        if (cursor < end && is_delim(delimSet, cursor)) {
            do {
                cursor++;
            } while (cursor < end && is_delim(delimSet, cursor));
        }
        if (*cursor != '\0' && tokenIndex < list->count) {
            tokens[tokenIndex] = writePos;
            *writePos = '\0';
        }
        update_max_len(list, tokens, tokenIndex - 1);
        tokenIndex++;
    }

    *writePos = '\0';
    if (tokenIndex > list->count) {
        return list;
    }
    update_max_len(list, tokens, tokenIndex - 1);
    return list;
}
