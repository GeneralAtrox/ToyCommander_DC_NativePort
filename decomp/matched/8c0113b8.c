#include "tc_rt.h"

/* Copies one 48-byte entry, word pairs in the original order:
 * read the high word, read the low word, write low, write high. */
static void copy_entry(u32 dst, u32 src)
{
    u32 off;
    u32 hi;
    u32 lo;

    for (off = 0; off < 48; off += 8) {
        hi = rd32(src + off + 4);
        lo = rd32(src + off);
        wr32(dst + off, lo);
        wr32(dst + off + 4, hi);
    }
}

u32 fn_8c0113b8(u32 param_1, u32 param_2, u32 param_3)
{
    u32 count;
    u32 entry;
    u32 q;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr4;
    f32 fr8;
    f32 fr9;

    if ((s32)param_3 < 0) {
        copy_entry(param_1, param_2);
        return 0;
    }

    count = rd32(rd32(param_2 + 0x34) + 0x40);
    if (param_3 >= count) {
        entry = 0;
    } else {
        entry = rd32(param_2 + 0x44) + param_3 * 48;
    }

    if (entry == 0) {
        copy_entry(param_1, param_2);
        return 0;
    }

    copy_entry(param_1, entry);

    q = param_1 + 0x24;
    fr5 = rdf32(q);
    fr9 = rdf32(param_2 + 0x24);
    fr6 = rdf32(q + 4);
    fr7 = rdf32(q + 8);
    fr8 = rdf32(param_2 + 0x28);
    fr4 = rdf32(param_2 + 0x2c);

    fr5 = fr5 + fr9;
    fr6 = fr6 + fr8;
    fr7 = fr7 + fr4;

    wrf32(q + 8, fr7);
    wrf32(q + 4, fr6);
    wrf32(q, fr5);
    return 1;
}
