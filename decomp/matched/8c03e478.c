#include "tc_rt.h"

/* Calls 0x8c03ded8 with r4 = k, r5 = cnt, r6 = first, r7 = last, and the pushed fifth argument s0. */
static void call_8c03ded8(u32 k, u32 cnt, u32 first, u32 last, u32 s0)
{
    TcArgs a = {{0, 0, 0, 0}, {0}, {0}};

    a.r[0] = k;
    a.r[1] = cnt;
    a.r[2] = first;
    a.r[3] = last;
    a.s[0] = s0;
    (void)tc_call(0x8c03ded8u, &a);
}

/* One entry of the second pass. p is the entry pointer, k the entry index (r4). */
static void block_8c03e478(u32 k, u32 p, u32 cnt, u32 first, u32 last)
{
    if (rd32(0x8c0a72fcu) == 2) {
        if ((rd32(p) & 8u) != 0) {
            call_8c03ded8(k, cnt, first, last, rd32(rd32(0x8c0d63bcu) + 8u));
        }
    } else if (rd32(0x8c0a5ac4u) != 0) {
        call_8c03ded8(k, cnt, first, last, rd32(0x8c0a5ffcu));
    } else if ((rd32(p) & 3u) != 0) {
        call_8c03ded8(k, cnt, first, last, rd32(0x8c0a5ffcu));
    }
}

void fn_8c03e478(void)
{
    u32 mode;
    u32 e;
    u32 v;
    u32 i;
    u32 k;
    u32 p;
    u32 n;
    u32 r11 = 0;
    u32 r12 = 0xffffffffu;
    u32 r13 = 0xffffffffu;

    /* First pass: count the entries with the flag bits set, remember the first and last index. */
    mode = rd32(0x8c0a72fcu);
    e = 0x8c0d5904u;
    for (i = 0; i < 4; i++) {
        v = rd32(e);
        if ((mode == 2 ? (v & 8u) : (v & 3u)) != 0) {
            r11 += 1;
            if (r13 == 0xffffffffu) {
                r13 = i;
            } else {
                r12 = i;
            }
        }
        e += 620u;
    }

    /* Second pass: call 0x8c03ded8 for each entry that qualifies. */
    p = 0x8c0d5904u;
    for (k = 0; k < 4; k++) {
        block_8c03e478(k, p, r11, r13, r12);
        p += 620u;
    }

    /* Third pass: append entries to the table at 0x8c0d58f4 if 0x8c0a5ac4 is nonzero. */
    if (rd32(0x8c0a5ac4u) != 0) {
        wr32(0x8c0a72dcu, 0);
        e = 0x8c0d5904u;
        for (i = 0; i < 4; i++) {
            v = rd32(e);
            if ((v & 9u) != 0) {
                n = rd32(0x8c0a72dcu);
                wr32(0x8c0a72dcu, n + 1);
                wr32(0x8c0d58f4u + n * 4u, e + 388u);
            }
            e += 620u;
        }
    }
}
