#include "tc_rt.h"

/* One record check, shared by the four blocks of the original (r13 = rec). */
static void blk_8c0671b0(u32 rec)
{
    TcArgs a = {0};
    u32 r0;
    u32 flags;

    a.r[0] = rd32(rec + 4u);
    r0 = tc_call(0x8c0b627cu, &a);
    if (r0 != 0u) {
        if ((rd32(rec) & 2u) == 0u) {
            flags = rd32(rec) & 0xfffffff9u;
            wr32(rec, flags | 3u);
            a.r[0] = rd32(rec + 4u);
            r0 = tc_call(0x8c06717eu, &a);
            wr32(rec + 0xcu, r0);
        }
    }
    else {
        a.r[0] = rd32(rec + 8u);
        r0 = tc_call(0x8c0b627cu, &a);
        if (r0 == 0u) {
            wr32(rec, rd32(rec) & 0xfffffff9u);
        }
        else if ((rd32(rec) & 4u) == 0u) {
            flags = rd32(rec) & 0xfffffff9u;
            wr32(rec, flags | 5u);
            a.r[0] = rd32(rec + 8u);
            r0 = tc_call(0x8c06717eu, &a);
            wr32(rec + 0xcu, r0);
        }
    }
}

void fn_8c0671b0(void)
{
    u32 rec;
    u32 count;

    rec = 0x8c0fd894u;
    count = 4u;
    do {
        blk_8c0671b0(rec);
        count = count - 1u;
        rec = rec + 0x614u;
        blk_8c0671b0(rec);
        count = count - 1u;
        rec = rec + 0x614u;
        blk_8c0671b0(rec);
        count = count - 1u;
        rec = rec + 0x614u;
        blk_8c0671b0(rec);
        count = count - 1u;
        rec = rec + 0x614u;
    } while (count != 0u);
}
