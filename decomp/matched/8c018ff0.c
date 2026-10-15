#include "tc_rt.h"

void fn_8c018ff0(void)
{
    TcArgs args = {{0}};
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r5 = 0;
    u32 r6 = 0;
    u32 r7 = 0;
    u32 r12;
    int tail = 1; /* 1: reach LAB_8c0190e4 (tail call to 8c01ba36); 0: reach LAB_8c0190f2 (plain return) */

    wr32(0x8c0c78a0, 0x8c0c73d8);
    r4 = rd32(0x8c0a72fc);

    if ((s32)r4 > 0) {
        if (r4 == 2) {
            args.r[0] = r4;
            args.r[1] = r5;
            args.r[2] = r6;
            args.r[3] = r7;
            (void)tc_call(0x8c040bf6, &args);
        }
    } else {
        r3 = rd32(0x8c0a5ac4);
        r5 = 0x8c0a72d4;
        r6 = 0x8c0a4110;
        r7 = 0xfffffffdu;

        if (r3 != 0) {
            r4 = 0x8c0d5904;
            r12 = 4;
            do {
                r3 = rd32(r4);
                if ((r3 & 1) != 0 &&
                    (rd32(rd32(r4 + 0x220) + 0xc) & 2) != 0 &&
                    (rd32(0x8c0a4110) & 2) != 0 &&
                    (rd32(0x8c0a4110) & 0x10) == 0) {
                    r3 = rd32(r6);
                    r3 |= 0x10;
                    wr32(r6, r3);
                    r3 = rd32(r4 + 0x220);
                    r2 = rd32(r3 + 0xc);
                    r2 &= r7;
                    wr32(r3 + 0xc, r2);
                    r3 = rd32(r5);
                    wr32(0x8c0a72d8, r3);
                    wr32(r5, r4);
                    tail = 0;
                    break;
                }
                r12 -= 1;
                r4 += 0x26c;
            } while ((s32)r12 > 0);
        } else {
            r4 = rd32(r5);
            if (r4 != 0 &&
                (rd32(rd32(r4 + 0x220) + 0xc) & 2) != 0 &&
                (rd32(0x8c0a4110) & 2) != 0 &&
                (rd32(0x8c0a4110) & 0x190) == 0) {
                r2 = rd32(r6);
                r2 |= 0x10;
                wr32(r6, r2);
                r3 = rd32(r5);
                r3 = rd32(r3 + 0x220);
                r2 = rd32(r3 + 0xc);
                r2 &= r7;
                wr32(r3 + 0xc, r2);
                tail = 0;
            }
        }
    }

    if (tail) {
        args.r[0] = r4;
        args.r[1] = r5;
        args.r[2] = r6;
        args.r[3] = r7;
        (void)tc_call(0x8c01ba36, &args);
    }
}
