#include "tc_rt.h"

void fn_8c04c928(u32 param_1, u32 param_2, s32 param_3, s32 param_4)
{
    u32 dst = param_1;
    u32 src = param_2;
    u32 remain = (u32)param_3;
    u32 flags;
    u32 bits;
    u32 bit;
    u32 tok;
    u32 b2;
    u32 len;
    u32 off;
    u32 from;
    u32 t;
    u8 v;

    if ((s32)remain <= 0) {
        return;
    }

    bits = 8;
    flags = rd8(src);
    src = src + 1;

    for (;;) {
        bit = flags & 1;
        flags = flags >> 1;
        tok = rd8(src);
        src = src + 1;

        if (bit != 0) {
            wr8(dst, (u8)tok);
            dst = dst + 1;
            remain = remain - 1;
        } else {
            b2 = rd8(src);
            src = src + 1;
            len = (tok & 0xf) + (u32)param_4;
            off = ((b2 << 8) | tok) >> 4;
            remain = remain - len;
            from = dst + ~off;

            if (off != 0) {
                do {
                    v = rd8(from);
                    from = from + 1;
                    len = len - 1;
                    wr8(dst, v);
                    dst = dst + 1;
                } while (len != 0);
            } else {
                v = rd8(dst - 1);
                dst = dst + len;
                t = dst;
                do {
                    len = len - 1;
                    t = t - 1;
                    wr8(t, v);
                } while (len != 0);
            }
        }

        if ((s32)remain <= 0) {
            return;
        }

        bits = bits - 1;
        if (bits == 0) {
            bits = 8;
            flags = rd8(src);
            src = src + 1;
        }
    }
}
