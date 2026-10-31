#include "game.h"

/* Next byte of the decoder's input stream: the source byte XOR the rolling 4-byte key. */
static u32 Stream_ReadByte(u8 *state)
{
    u8 **cursor = (u8 **)(state + 0x1044);
    u32 *key_index = (u32 *)(state + 0x10fc);
    u8 *src = *cursor;
    u32 index;

    *cursor = src + 1;
    index = *key_index;
    *key_index = index + 1u;
    return (u32)(*src ^ state[0x10f8 + (index & 3u)]);
}

/* Reads a selector byte and the two table rows of its pair slot. Returns the selector. */
static u32 Stream_ReadPair(u8 *state)
{
    u32 selector = Stream_ReadByte(state);
    u8 *pair = state + 0x260 + 2u * selector;

    pair[0] = (u8)Stream_ReadByte(state);
    pair[1] = (u8)Stream_ReadByte(state);
    return selector;
}

/* The 16-byte parameter record of a selector. */
static const u32 *Selector_Params(u32 selector)
{
    return (const u32 *)((const u8 *)g_hugeVal + 0x2b4) + 4u * selector;
}

/* Fills one output entry from the rows of the selected pair. */
static void FillEntry(u8 *state, u32 selector, u32 out_index, u32 row_index)
{
    s32 *out_a = (s32 *)(state + 0x644);
    s32 *out_b = (s32 *)(state + 0x444);
    u8 *pair = state + 0x260 + 2u * selector;
    u32 row;
    u32 value;

    row = pair[0];
    value = (u32)(s32)((s16 *)(state + 0x60 + (row << 8)))[row_index];
    out_a[out_index] = (s32)(((value << 16) + value) << 8);
    row = pair[1];
    value = (u32)(s32)((s16 *)(state + 0x60 + (row << 8)))[row_index];
    out_b[out_index] = (s32)value;
}

/* Builds the output tables and the per-slot pointers after the commands were read. */
static void Decoder_Finish(u8 *state, u8 *owner, u32 selector)
{
    u32 j;
    u32 *dst;
    u32 fill;
    u32 i;

    for (j = 0u; j < 64u; j++) {
        FillEntry(state, selector, 64u + j, j);
    }
    for (j = 0u; j < 64u; j++) {
        FillEntry(state, selector, j, 64u + j);
    }

    if (state[0x1110] > 3u && (state[0x1107] & 2u) == 0u) {
        Lib_MemFill(state + 0x444, 0u, 0x200u);
    }

    dst = *(u32 **)(state + 0x1080);
    /* the owner's handler, or the default one */
    fill = 0u;
    if (owner != NULL) {
        fill = *(u32 *)(owner + 0x50);
    }
    if (fill == 0u || fill == 0xffffffffu) {
        fill = (u32)(uintptr_t)Lib_DoNothing;
    }

    for (i = 0u; i < *(u32 *)(state + 0x2a0); i++) {
        ((u32 **)(state + 0x1060))[i] = dst;
        dst[state[0x59]] = fill;
        dst += state[0x59] + 1u;
    }
}

/* Decodes the command stream of a decoder state: three command groups, then fills the tables. */
u32 Stream_DecodeCommands(void *decoder_state, void *owner)
{
    s32 param_1 = (s32)(uintptr_t)decoder_state;
    s32 param_2 = (s32)(uintptr_t)owner;
    u8 *state = (u8 *)(uintptr_t)(u32)param_1;
    u8 *owner_local = (u8 *)(uintptr_t)(u32)param_2;
    u32 saved_params[2];
    u32 selector = 0u;
    s32 result;

    for (result = (s32)Stream_ExpectTag(param_1, (s32)0xa0000103u); result > 0;
         result = (s32)Stream_ExpectTag(param_1, (s32)0xa0000103u)) {
        const u32 *params;

        selector = Stream_ReadPair(state);
        if (selector == 0u) {
            Object_ResetHandlerColumn(param_1, 0);
            continue;
        }
        params = Selector_Params(selector);
        Gfx_FillCellColumn((void *)(uintptr_t)param_1, (s32)selector, (s32)params[0], params[1], (s32)params[2], (s32)params[3]);
    }
    if (result >= 0) {
        Decoder_Finish(state, owner_local, selector);
        return 0u;
    }

    for (result = (s32)Stream_ExpectTag(param_1, (s32)0xa000010bu); result > 0;
         result = (s32)Stream_ExpectTag(param_1, (s32)0xa000010bu)) {
        const u32 *params;
        u32 arg;

        selector = Stream_ReadPair(state);
        arg = Stream_ReadByte(state);
        if (selector == 0u) {
            Object_ResetHandlerColumn(param_1, (s32)arg);
            continue;
        }
        params = Selector_Params(selector);
        saved_params[1] = (u32)(uintptr_t)params;
        saved_params[0] = (u32)(uintptr_t)params;
        if (selector > 21u) {
            Shc_FillRowPattern((void *)(uintptr_t)param_1, (s32)arg, (s32)params[0], params[1], (s32)params[2], params[3]);
        } else {
            Gfx_FillCellColumn((void *)(uintptr_t)param_1, (s32)arg, (s32)params[0], params[1], (s32)params[2], (s32)params[3]);
        }
    }
    if (result >= 0) {
        Decoder_Finish(state, owner_local, selector);
        return 0u;
    }

    for (result = (s32)Stream_ExpectTag(param_1, (s32)0xa000010eu); result > 0;
         result = (s32)Stream_ExpectTag(param_1, (s32)0xa000010eu)) {
        u32 kind = Stream_ReadPair(state);
        u32 a = Stream_ReadByte(state);
        u32 b = Stream_ReadByte(state);
        u32 c = Stream_ReadByte(state);
        u32 d = Stream_ReadByte(state);

        if (kind == 0u) {
            Object_ResetHandlerColumn(param_1, 0);
            continue;
        }
        Gfx_FillCellColumn((void *)(uintptr_t)param_1, (s32)kind, (s32)a, b, (s32)c, (s32)d);
    }
    Decoder_Finish(state, owner_local, selector);
    (void)saved_params;
    return 0u;
}
