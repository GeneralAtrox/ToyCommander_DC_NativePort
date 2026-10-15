#include "tc_rt.h"

/* Call to 0x8c04362c (Ghidra: u32 fn_8c04362c(void)). No argument registers are compared. */
static u32 call_8c04362c(void)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    return tc_call(0x8c04362cu, &args);
}

void fn_8c038ec0(void)
{
    u32 stream;   /* r9: byte stream pointer, advanced by every byte read */
    u32 s;        /* stack[0]: struct pointer */
    u32 arr;      /* s + 0xac: array of 12-byte entries */
    u32 base;
    u32 b;        /* y * W * Q: base index of the current row */
    u32 idx;
    u32 e;        /* arr + 12 * idx: entry pointer */
    u32 v;
    u32 val;
    u32 hdr;
    u32 node;
    s32 y;
    s32 x;
    s32 w;
    s32 q;
    s32 k;
    s32 cnt;
    s32 p12;

    base = rd32(0x8c0c78a0u);
    stream = rd32(base + 200u);
    s = rd32(base + 204u);
    arr = s + 0xacu;
    y = 0;

    if ((s32)rd32(s + 0x44u) > 0) {
        do {
            w = (s32)rd32(s + 0x40u);
            q = (s32)rd32(s + 0x3cu);
            b = (u32)y * (u32)w * (u32)q;
            x = 0;
            if ((s32)rd32(s + 0x40u) > 0) {
                do {
                    q = (s32)rd32(s + 0x3cu);
                    idx = (u32)x * (u32)q + b;
                    k = q;
                    if (q > 0) {
                        do {
                            v = rd8(stream);
                            stream = stream + 1u;
                            if (v != 0xffu) {
                                e = arr + idx * 12u;
                                if (v > 0u) {
                                    cnt = (s32)v;
                                    do {
                                        wr32(s + 0x58u, rd32(s + 0x58u) + 1u);
                                        node = call_8c04362c();
                                        wr32(node, rd32(e + 4u));
                                        cnt = cnt - 1;
                                        val = rd8(stream);
                                        stream = stream + 1u;
                                        wr32(node + 4u, val * 372u + rd32(rd32(0x8c0c78a0u) + 196u));
                                        wr32(node + 8u, 8u);
                                        wr32(e + 4u, node);
                                    } while (cnt > 0);
                                }
                            } else {
                                e = arr + idx * 12u;
                                base = rd32(0x8c0c78a0u);
                                hdr = rd32(base + 196u);
                                p12 = (s32)rd32(rd32(base + 192u) + 0x58u);
                                if (p12 > 0) {
                                    do {
                                        wr32(s + 0x58u, rd32(s + 0x58u) + 1u);
                                        node = call_8c04362c();
                                        wr32(node, rd32(e + 4u));
                                        p12 = p12 - 1;
                                        wr32(node + 4u, hdr);
                                        wr32(node + 8u, 8u);
                                        wr32(e + 4u, node);
                                        hdr = hdr + 372u;
                                    } while (p12 > 0);
                                }
                            }
                            idx = idx + 1u;
                            k = k - 1;
                        } while (k > 0);
                    }
                    x = x + 1;
                } while (x < (s32)rd32(s + 0x40u));
            }
            y = y + 1;
        } while (y < (s32)rd32(s + 0x44u));
    }
}
