#include "game.h"

/* Word / halfword / byte fields of the renderer context (no struct declared for it). */
static u32 *ctx_word(u8 *ctx, u32 offset)
{
    return (u32 *)(ctx + offset);
}

static s16 ctx_half(const u8 *ctx, u32 offset)
{
    return *(const s16 *)(ctx + offset);
}

/* SH-4 SHAD: shift left by n, or arithmetically right by -n when n is negative. */
static u32 shift_arith(u32 x, u32 n)
{
    u32 amount = n & 0x1fu;
    if ((s32)n >= 0) {
        return x << amount;
    }
    if (amount == 0u) {
        return (((s32)x) < 0) ? 0xffffffffu : 0u;
    }
    return (u32)(((s32)x) >> (32u - amount));
}

/* Next span code from the code stream: the stream jumps to a new block (indexed by the jump stream)
 * when the code's low bit is set. */
static s32 next_code(const u8 *ctx, const s8 **codes, const s8 **jumps)
{
    s32 code = **codes;
    *codes = *codes + 1;
    if (code & 1) {
        s32 block = **jumps;
        *jumps = *jumps + 1;
        *codes = (const s8 *)(uintptr_t)(*(const u32 *)(ctx + 0x2a4) + (u32)(block << 3));
    }
    return code;
}

/* Decodes the span rows of a run-length encoded image in strips of rows, building each row's span
 * list and passing it on to fn_8c09f2ac, advancing the r13/r14 output pointers per strip. */
void fn_8c09de06(s32 param_1, s32 param_2, s32 param_3, s32 param_4, s32 param_5, s32 param_6, s32 param_7, u32 param_8, s32 param_9, s32 param_10)
{
    u8 *ctx = (u8 *)(uintptr_t)(u32)param_1;
    const s8 *jumps = (const s8 *)(uintptr_t)sh4_r(9);
    const s8 *codes = (const s8 *)(uintptr_t)sh4_r(10);
    u32 out_b = sh4_r(13);
    u32 out_a = sh4_r(14);
    s32 remaining = param_2;
    s32 rows = param_3;
    s32 strip_size = param_4;
    u32 origin = *ctx_word(ctx, 0x2b0);
    u32 *base;
    u32 half = 0u;
    u32 frame[15];
    s32 pass;

    fn_8c09ce34();
    base = (u32 *)(uintptr_t)*ctx_word(ctx, 0x1088);
    for (pass = 0; pass < param_5; pass++) {
        u32 *cursor;
        s32 line;

        if (remaining < rows) {
            rows = remaining;
            strip_size = rows * (s32)(*ctx_word(ctx, 0x2b0) * *ctx_word(ctx, 0x2a0));
        }
        remaining -= rows;

        /* clear the strip's buffer, eight words at a time */
        cursor = (u32 *)((u8 *)base + ((*ctx_word(ctx, 0x2a0) * (u32)rows) << 3));
        do {
            s32 k;
            for (k = 0; k < 8; k++) {
                cursor--;
                *cursor = 0u;
            }
        } while (cursor != base);

        for (line = 0; line < param_6; line++) {
            s32 row;

            for (row = 0; row < rows; row++) {
                s32 count = ctx_half(ctx, 0x54);
                u32 last = 0xffffffffu;
                u8 *span = (u8 *)(uintptr_t)*ctx_word(ctx, 0x105c);
                u8 *span_end = span + ((u32)count << 3);
                s32 i;
                u32 size;
                u32 offset;

                if (*ctx_word(ctx, 0x1098) == (u32)line) {
                    count = (s32)(Shc_DivU32(*ctx_word(ctx, 0x2a0), (u32)(s32)ctx_half(ctx, 0x14)) -
                                  (u32)(ctx_half(ctx, 0x54) * line));
                }

                for (i = 0; i < count; i++) {
                    s32 code = next_code(ctx, &codes, &jumps);
                    u32 x = (u32)(code >> 1) << 3;
                    s32 kind = next_code(ctx, &codes, &jumps) >> 1;

                    if (kind == 0 && last == x && span[2] < 0xf0u) {
                        /* extend the previous span */
                        span -= 8;
                        span[2] = (u8)((s32)(s8)span[2] + (*ctx_word(ctx, 0x2a0) >> 2));
                    } else {
                        *(u16 *)span = (u16)x;
                        span[2] = (u8)(*ctx_word(ctx, 0x2a0) >> 2);
                        last = x;
                        if (kind != 0) {
                            s32 column;
                            s32 texel_row;

                            sh4_set_r(9, (u32)(uintptr_t)jumps);
                            sh4_set_r(10, (u32)(uintptr_t)codes);
                            column = fn_8c09dc34((s32)(uintptr_t)ctx);
                            sh4_set_r(9, (u32)(uintptr_t)jumps);
                            sh4_set_r(10, (u32)(uintptr_t)codes);
                            texel_row = fn_8c09dc34((s32)(uintptr_t)ctx) - 1;
                            if (kind == 2) {
                                texel_row = texel_row + 1 + (s32)*ctx_word(ctx, 0x1084);
                            }
                            *(u16 *)span = (u16)(*(s16 *)span | 1);
                            *(u32 *)(span + 4) =
                                (*ctx_word(ctx, 0x2b0) * (u32)texel_row + (u32)(column >> 1)) << 2;
                        }
                    }
                    span += 8;
                }

                /* fill the rest with empty spans */
                while (span != span_end) {
                    *(u16 *)span = (u16)((u32)ctx[0x59] << 3);
                    span += 8;
                }

                size = (u32)count * *ctx_word(ctx, 0x2a0);
                offset = shift_arith(shift_arith(size, 0u - (u32)param_9), param_8);
                half = (u32)((s32)size >> 1);
                sh4_set_r(13, out_b);
                sh4_set_r(14, out_a);
                fn_8c09f2ac((s32)(uintptr_t)ctx, (u32)(uintptr_t)frame, (s32)(origin - half),
                            (s32)((u32)param_7 - offset));
            }

            out_a -= ((u32)strip_size - half) << 2;
            out_b -= ((u32)strip_size - half) << 2;
            *ctx_word(ctx, 0x1058) = out_a;
        }

        out_a += (u32)param_10 << 2;
        *ctx_word(ctx, 0x1058) = out_a;
        out_b += (u32)param_10 << 2;
    }

    fn_8c09ce34();
    sh4_set_r(9, (u32)(uintptr_t)jumps);
    sh4_set_r(10, (u32)(uintptr_t)codes);
    sh4_set_r(13, out_b);
    sh4_set_r(14, out_a);
}
