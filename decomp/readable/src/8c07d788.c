#include "game.h"

/* The callee reads r5 as a float; this passes the word's bits through unchanged. */
static f32 word_as_f32(u32 bits)
{
    union {
        u32 word;
        f32 value;
    } pun;

    pun.word = bits;
    return pun.value;
}

/* Returns 1 if a point fails the box test or the six fn_8c07f4b8 checks, 0 if all pass. */
u32 fn_8c07d788(u32 param_1, u32 param_2, u32 param_3, u32 param_4)
{
    const f32 *corners = (const f32 *)(uintptr_t)param_3;
    const f32 *normals = (const f32 *)(uintptr_t)param_4;
    s32 pass;

    if (Lib_BoxContainsPoint((const f32 *)(uintptr_t)param_1, corners, normals) != 0) {
        return 1;
    }
    if (Lib_BoxContainsPoint((const f32 *)(uintptr_t)param_2, corners, normals) != 0) {
        return 1;
    }
    for (pass = 0; pass < 6; pass++) {
        if (fn_8c07f4b8(param_1, word_as_f32(param_2), (s32)param_3, (s32)param_4, pass) != 0) {
            return 1;
        }
    }
    return 0;
}
