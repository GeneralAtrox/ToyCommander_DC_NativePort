#include "tc_rt.h"

/* Byte-wise little-endian loads, as the original does them (mov.b + extu). */
static u32 rb(u32 a)
{
    return (u32)rd8(a);
}

static u32 rl16(u32 a)
{
    return rb(a) | (rb(a + 1u) << 8);
}

static u32 rl32(u32 a)
{
    return rb(a) | (rb(a + 1u) << 8) | (rb(a + 2u) << 16) | (rb(a + 3u) << 24);
}

u32 fn_8c06b6a8(u32 param_1, u32 param_2)
{
    u32 p = param_1;
    u32 o = param_2;
    u32 loc = 0x8cffdfe4u; /* r15 after the prologue: 0x8cffe000 - 0x1c */
    u32 cur;
    u32 end;
    u32 data_start = 0;
    u32 fmt = 0;
    u32 size = 0;
    u32 id;
    u32 r6;
    u32 done = 0;

    if (rl32(p) != 0x46464952u) { /* 'RIFF' */
        return 0;
    }
    end = p + 8u + rl32(p + 4u);
    if (rl32(p + 8u) != 0x45564157u) { /* 'WAVE' */
        return 0;
    }
    cur = p + 12u;

    for (;;) {
        id = rl32(cur);
        wr32(loc, id);
        size = rl32(cur + 4u);
        cur += 8u;
        r6 = cur;

        if (id == 0x20544d46u || id == 0x20746d66u) { /* 'FMT ' / 'fmt ' */
            u32 ch;
            u32 rate;
            u32 bits;

            fmt = rl16(r6);
            wr32(loc, fmt);
            if (fmt != 1u && fmt != 0x20u) {
                return 0;
            }
            ch = rl16(r6 + 2u);
            wr16(loc, (u16)ch);
            if (ch != 1u) {
                return 0;
            }
            rate = rl32(r6 + 4u);
            wr32(o + 4u, rate);
            bits = rl16(r6 + 14u);
            wr32(o + 8u, bits);
        } else if (id == 0x41544144u || id == 0x61746164u) { /* 'DATA' / 'data' */
            data_start = r6;
            wr32(o + 12u, size);
        }

        if (data_start != 0u && fmt != 0u) {
            done = 1u;
        }
        cur += size;
        if (cur >= end) {
            done = 1u;
        }
        if (done != 0u) {
            break;
        }
    }

    wr32(o, 0xFFFFFFFFu);
    if (rd32(o + 8u) == 0x10u) {
        u32 s;

        wr32(o, 0u);
        s = rd32(o + 12u);
        s = s + (((s32)s < 0) ? 1u : 0u);
        s = (u32)(((s32)s) >> 1);
        wr32(o + 16u, s);
    }

    if (rd32(o + 8u) == 8u) {
        wr32(o, 1u);
        wr32(o + 16u, rd32(o + 12u));
    }

    if (rd32(o + 8u) == 4u) {
        if (fmt != 0x20u) {
            return 0;
        }
        wr32(o, 2u);
        wr32(o + 16u, rd32(o + 12u) << 1);
    }

    if ((s32)rd32(o + 16u) > 0x10000) {
        wr32(o + 16u, 0x10000u);
    }

    if (rd32(o) == 0xFFFFFFFFu) {
        return 0;
    }
    wr32(o + 20u, data_start);
    return 1;
}
