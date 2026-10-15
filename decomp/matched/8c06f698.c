#include "tc_rt.h"

void fn_8c06f698(u32 param_1, u32 param_2)
{
    /* r15 = 0x8cffe000 at entry; after mov.l r13,@-r15, sts.l PR,@-r15 and add #-0x38,r15
       the frame base is 0x8cffe000 - 0x40 = 0x8cffdfc0. */
    u32 f = 0x8cffdfc0u;
    u32 src;
    u32 v;
    TcArgs a = {{0}, {0}, {0}, {0}};

    /* mov r4,@r15 ; mov.l r5,@(4,r15) */
    wr32(f, param_1);
    wr32(f + 4, param_2);

    /* call 0x8c0624b6(f+8, s16 [p+0xc], s16 [p+0xe], s16 [p+0x10]) */
    a.r[0] = f + 8;
    v = (u32)(s32)(s16)rd16(param_2 + 0x10);
    a.r[3] = v;
    v = (u32)(s32)(s16)rd16(param_2 + 0xe);
    a.r[2] = v;
    v = (u32)(s32)(s16)rd16(param_2 + 0xc);
    a.r[1] = v;
    (void)tc_call(0x8c0624b6u, &a);

    /* copy 12 bytes from param_2 to f+0x2c..f+0x37 */
    src = rd32(f + 4);
    v = rd32(src);
    wr32(f + 0x2c, v);
    v = rd32(src + 4);
    wr32(f + 0x30, v);
    v = rd32(src + 8);
    wr32(f + 0x34, v);

    /* call 0x8c0615e0(param_1, param_1, f+8) */
    {
        TcArgs b = {{0}, {0}, {0}, {0}};
        b.r[0] = param_1;
        b.r[1] = rd32(f);
        b.r[2] = f + 8;
        (void)tc_call(0x8c0615e0u, &b);
    }
}
