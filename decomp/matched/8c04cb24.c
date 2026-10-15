#include "tc_rt.h"

u32 fn_8c04cb24(u32 param_1, u32 param_2)
{
    u32 r4 = param_1;
    u32 r5 = param_2;
    u8 c;

    if (r4 == 0) {
        return 0;
    }
    if (rd8(r4) == 0) {
        return 0;
    }

    /* LAB_8c04cb38: scan until NUL or ';' */
    for (;;) {
        c = rd8(r4);
        if (c == 0) {
            break;
        }
        if ((s32)(s8)c == 0x3b) {
            break;
        }
        /* LAB_8c04cb32: copy one byte */
        c = rd8(r4);
        r4 = r4 + 1;
        wr8(r5, c);
        r5 = r5 + 1;
    }

    /* LAB_8c04cb44: terminate destination */
    wr8(r5, 0);
    c = rd8(r4);
    if (c != 0) {
        r4 = r4 + 1;
    }
    return r4;
}
