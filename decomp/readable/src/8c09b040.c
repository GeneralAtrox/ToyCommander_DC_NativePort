#include "game.h"

typedef void (*CellHandler)(void *, u32);

/* Fills one column of the object's handler table: every row's cell at column_val gets a handler. The handler is
 * Gfx_RunChainStep when the object's 16-bit flags word has (flags & 3) == 2, else Gfx_SpanDispatch. The row stride
 * is the byte at +0x59 plus one. Field reads are repeated each row, as the table writes may change them. */
void Object_ResetHandlerColumn(s32 object_addr, s32 column_val)
{
    u8 *object = (u8 *)(uintptr_t)object_addr;
    CellHandler handler = Gfx_SpanDispatch;
    u32 row;

    if ((*(u16 *)(object + 0x1104) & 3) == 2) {
        handler = Gfx_RunChainStep;
    }

    for (row = 0; row < *(u32 *)(object + 0x2a0); row++) {
        u32 stride = *(u8 *)(object + 0x59) + 1u;
        CellHandler *table = (CellHandler *)(uintptr_t)*(u32 *)(object + 0x1080);
        CellHandler *cell = table + (stride * row + (u32)column_val);

        *cell = handler;
    }
}
