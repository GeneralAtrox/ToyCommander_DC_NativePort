#include "game.h"

/* A callback stored in the descriptor; -1 means none. */
typedef void (*DescCallback)(s32 param_r4, s32 param_r5);

enum { NO_CALLBACK = -1 };

/* Starts a new pass of the stream at ctx with the descriptor desc (may be NULL): picks the buffer half,
 * sets the read cursor and data pointer, offsets the data pointer by desc's position, clears the buffer,
 * fills the line table and runs desc's callbacks. Returns -6 when desc has no update callback. */
s32 Lib_MovieBeginPass(void *stream, void *desc)
{
    s32 param_1 = (s32)(uintptr_t)stream;
    s32 param_2 = (s32)(uintptr_t)desc;
    u8 *ctx = (u8 *)(uintptr_t)(u32)param_1;
    u8 *desc_local = (u8 *)(uintptr_t)(u32)param_2;
    s32 width = *(s16 *)(ctx + 0x50);
    s32 step;
    u8 *cursor;
    s32 i;

    if (*(u32 *)(ctx + 0x10b4) == 0) {
        *(u32 *)(ctx + 0x104c) = *(u32 *)(ctx + 0x10ac);
        *(u32 *)(ctx + 0x10b4) = 1;
        step = width + 1;
    } else {
        s32 cells = (s32)((u32)*(s16 *)(ctx + 0x52) * (u32)(width + 1));
        *(u32 *)(ctx + 0x104c) = *(u32 *)(ctx + 0x10ac) + (u32)(cells / 2) * 4u;
        *(u32 *)(ctx + 0x10b4) = 0;
        step = -*(s16 *)(ctx + 0x50) - 1;
    }
    *(s32 *)(ctx + 0x1084) = step;
    if ((*(u16 *)(ctx + 0x1104) & 3u) != 2u) {
        *(u32 *)(ctx + 0x10b4) = 0;
        *(u32 *)(ctx + 0x1084) = 0;
    }

    *(u32 *)(ctx + 0x1044) = *(u32 *)(ctx + 0x1100);
    cursor = (u8 *)(uintptr_t)*(u32 *)(ctx + 0x1044);
    *(u32 *)(ctx + 0x1044) = (u32)(uintptr_t)(cursor + 1);
    *(u32 *)(ctx + 0x1048) = (u32)((s32)*(s8 *)cursor * 8) + *(u32 *)(ctx + 0x2a4);

    if (desc_local != NULL) {
        s32 row = *(s16 *)(desc_local + 0x28) + *(s16 *)(ctx + 0x12);
        s32 col = *(s16 *)(desc_local + 0x26) + *(s16 *)(ctx + 0x10);
        u32 *data = (u32 *)(ctx + 0x1054);
        u32 pitch;

        *data = *(u32 *)(desc_local + 0x4);
        pitch = Gfx_ClassifyKind((void *)(uintptr_t)param_2);
        *data += (u32)((s32)((u32)col * pitch) / 4 * 4);
        *data += (u32)((s32)((u32)row * (u32)*(s16 *)(desc_local + 0x1c)) / 4 * 4);

        if (*(u32 *)(desc_local + 0x4c) != NO_CALLBACK) {
            DescCallback begin = (DescCallback)(uintptr_t)*(u32 *)(desc_local + 0x4c);
            begin(param_2, param_2);
        }
        if (*(u32 *)(desc_local + 0x50) == NO_CALLBACK) {
            return 0xfffffffau;
        }
    }

    if ((*(u16 *)(ctx + 0x1104) & 3u) != 1u) {
        Lib_MemFill((void *)(uintptr_t)*(u32 *)(ctx + 0x104c), 0x80u, *(u32 *)(ctx + 0x2b0) << 2);
    }

    for (i = 0; i < *(s32 *)(ctx + 0x108c); i++) {
        u16 *line = (u16 *)(uintptr_t)(*(u32 *)(ctx + 0x105c) + (u32)i * 8u);
        *line = (u16)(*(ctx + 0x59) * 8u);
    }

    Lib_CallPreserveRegs((u32)param_1);
    if (desc_local != NULL && *(u32 *)(desc_local + 0x54) != NO_CALLBACK) {
        DescCallback end = (DescCallback)(uintptr_t)*(u32 *)(desc_local + 0x54);
        end(param_1, param_2);
    }
    return 0;
}
