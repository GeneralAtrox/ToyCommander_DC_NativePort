#include "tc_rt.h"

/* fn_8c068320: r4 = string, returns its length in r0 */
static u32 call_8c068320(u32 s)
{
    TcArgs a = {0};
    a.r[0] = s;
    return tc_call(0x8c068320, &a);
}

/* fn_8c067e88: r4 = index, r0 = buffer, r1 = source string */
static void call_8c067e88(u32 index, u32 buf, u32 src)
{
    TcArgs a = {0};
    a.r[0] = index;
    a.rlo[0] = buf;
    a.rlo[1] = src;
    (void)tc_call(0x8c067e88, &a);
}

/* fn_8c0682e4: r4 = destination, r5 = source */
static void call_8c0682e4(u32 dst, u32 src)
{
    TcArgs a = {0};
    a.r[0] = dst;
    a.r[1] = src;
    (void)tc_call(0x8c0682e4, &a);
}

/* fn_8c068304: r4 = string, r5 = character, returns pointer in r0 */
static u32 call_8c068304(u32 s, u32 ch)
{
    TcArgs a = {0};
    a.r[0] = s;
    a.r[1] = ch;
    return tc_call(0x8c068304, &a);
}

/* fn_8c0681c4: r4 = dst, r5 = src, r6 = length */
static void call_8c0681c4(u32 dst, u32 src, u32 len)
{
    TcArgs a = {0};
    a.r[0] = dst;
    a.r[1] = src;
    a.r[2] = len;
    (void)tc_call(0x8c0681c4, &a);
}

void fn_8c04d6de(u32 param_1)
{
    u32 buf = 0x8c0df504;
    u32 src = 0x8c0df938;
    u32 path = param_1;
    u32 len;
    u32 idx;
    u32 p;
    u32 t;
    u8 c;

    if (rd8(path) == 0x5c) {
        wr8(buf, 0);
    } else {
        len = call_8c068320(src);
        idx = len - 1;
        call_8c067e88(idx, buf, src);
        c = rd8(buf + idx);
        if (c != 0x5c && c != 0x2f) {
            wr8(buf + idx + 1, 0x5c);
            wr8(buf + idx + 2, 0);
        }
    }

    len = call_8c068320(path);
    idx = len - 1;
    if ((s32)idx > 0) {
        c = rd8(path + idx);
        if (c == 0x5c || c == 0x2f) {
            wr8(path + idx, 0);
        }
    }
    call_8c0682e4(buf, path);

    t = call_8c068304(buf, 0x2e);
    while (t != 0) {
        p = t;
        c = rd8(p);
        while (c == '.' || c == '\\' || c == '/') {
            p++;
            c = rd8(p);
        }

        wr8(t, 0);
        if (rd8(t + 1) == '.') {
            t = t - 1;
            c = rd8(t);
            if (c == '\\' || c == '/') {
                t = t - 1;
            }
            while (t > buf) {
                c = rd8(t);
                if (c == '\\' || c == '/') {
                    break;
                }
                t = t - 1;
            }
            if (t == buf) {
                t = t + 1;
            }
        }

        if (rd8(p) == 0) {
            wr8(t, 0);
        } else {
            len = call_8c068320(p);
            call_8c0681c4(t, p, len);
        }
        t = call_8c068304(buf, 0x2e);
    }
}
