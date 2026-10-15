#include "tc_rt.h"

void fn_8c04a8ca(void)
{
    u32 flag;
    u32 base;
    u32 end;
    u32 p;
    u32 c;
    TcArgs args = {0};

    /* mov.l @r3,r0; tst #1,r0; movt r0; mov.l r0,@r7 (delay slot) */
    flag = (u32)((rd32(0x8c0e0078) & 1) == 0);
    wr32(0x8c0da2ac, flag);

    /* r5 = 0x8c0d99a8; r6 = r5 + 0x900 (end, unsigned) */
    base = 0x8c0d99a8;
    end = base + 0x900;

    if (flag != 0) {
        /* LAB_8c04a8de: fill bytes at +0x1f and +0x43 with 0x0f */
        if (base < end) {
            p = base;
            do {
                wr8(p + 0x1f, (u8)0x0f);
                p += 0x24;
                wr8(p + 0x1f, (u8)0x0f);
                p += 0x24;
            } while (p < end);
        }
    } else {
        /* LAB_8c04a8fc: copy byte +0x20 -> +0x1f and +0x44 -> +0x43 */
        if (base < end) {
            p = base;
            do {
                wr8(p + 0x1f, rd8(p + 0x20));
                p += 0x24;
                wr8(p + 0x1f, rd8(p + 0x20));
                p += 0x24;
            } while (p < end);
        }
    }

    /* LAB_8c04a91e: r2 = *(0x8c0da2ac), re-read after the loops */
    c = rd32(0x8c0da2ac);
    if (c == 0) {
        args.r[0] = 0;
        args.r[1] = 0x7f;
    } else {
        args.r[0] = 0x40;
        args.r[1] = 0x40;
    }
    args.r[2] = end;
    args.r[3] = 0x8c0da2ac;

    /* tail jmp to 0x8c0698fa with r4, r5 set */
    tc_call(0x8c0698fa, &args);
}
