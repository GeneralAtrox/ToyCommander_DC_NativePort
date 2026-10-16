#include "tc_rt.h"

/* Copies the next ';'-separated item of src into dst and returns the position after it (0 at end). */
u32 fn_8c04cb24(u32 param_1, u32 param_2)
{
    u32 src = param_1;
    u32 dst = param_2;
    if (src == 0 || rd8(src) == 0) {
        return 0;
    }
    while (rd8(src) != 0 && (s8)rd8(src) != 0x2c) {
        wr8(dst, rd8(src));
        src += 1;
        dst += 1;
    }
    wr8(dst, 0);
    if (rd8(src) != 0) {
        src += 1;
    }
    return src;
}
