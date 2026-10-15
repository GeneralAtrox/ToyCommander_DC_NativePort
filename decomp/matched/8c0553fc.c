#include "tc_rt.h"

static void call_void(u32 target, u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs args;

    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    (void)tc_call(target, &args);
}

void fn_8c0553fc(u32 param_1)
{
    u32 r5 = 0;
    u32 r6 = 0;
    u32 r13;
    u32 b;

    r13 = rd32(param_1) & 0xf9ffffffu;
    b = rd32(param_1 + 8);

    if ((b & 0x1c000000u) == 0x14000000u) {
        u32 r10;
        u32 c;
        u32 d;
        u32 y;

        r5 = 3;
        if ((b & 0x00100000u) == 0) {
            r10 = 3;
        } else {
            r10 = 1;
        }
        if ((r13 & 0x00000008u) != 0) {
            c = rd32(param_1 + 12);
            if (c == 0) {
                r13 &= 0xfffffff7u;
            } else if ((b & 0x00080000u) == 0) {
                d = rd32(c + 0x34);
                if (d == 1) {
                    r5 = 2;
                } else if (d != 0) {
                    r5 = 1;
                }
            }
        }
        y = b & 0x000000c0u;
        if (y == 0 || y == 0x40) {
            r6 = r5;
        } else if (y == 0x80) {
            r6 = r10;
        } else {
            r6 = r5 & r10;
        }
        if (r6 != 3) {
            if (r6 == 2 && (b & 0xe0000000u) == 0x80000000u) {
                r13 |= 0x04000000u;
            } else {
                r13 |= 0x02000000u;
            }
        }
    } else if ((b & 0x1c000000u) != 0) {
        r13 |= 0x02000000u;
    }

    if ((r13 & 0x02000000u) != 0) {
        wr32(0x8c0fc3b8u, 2);
        call_void(0x8c07553cu, 0x8c0fc3b8u, r5, r6, 0x02000000u);
    } else if ((r13 & 0x04000000u) != 0) {
        wr32(0x8c0fc3b8u, 1);
        call_void(0x8c07554cu, 0x8c0fc3b8u, r5, r6, 0x02000000u);
    } else {
        wr32(0x8c0fc3b8u, 0);
        call_void(0x8c07552cu, 0x8c0fc3b8u, r5, r6, 0x02000000u);
    }

    wr32(param_1, r13);
    call_void(0x8c07557cu, param_1, r5, r6, 0x02000000u);
}
