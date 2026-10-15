#include "tc_rt.h"

u32 fn_8c05d42c(s32 param_1, s32 param_2)
{
    TcArgs args = {0};
    u32 r13 = (u32)param_1;
    u8 flags;
    u32 ret;

    /* prologue: mov.l r13,@-r15; sts.l PR,@-r15; add #-4,r15; mov.l r5,@r15 */
    wr32(0x8cffdffc, sh4_r(13));
    wr32(0x8cffdff4, (u32)param_2);

    flags = rd8(r13 + 0x30);
    if ((flags & 2) != 0) {
        /* jsr @r3 -> 0x8c081b40 with r1 = 0x1c02, r2 = r13 + 0x30, r0 = sign-extended byte */
        args.r[0] = r13;
        args.r[1] = (u32)param_2;
        args.rlo[0] = (u32)(s32)(s8)flags;
        args.rlo[1] = 0x1c02;
        args.rlo[2] = r13 + 0x30;
        args.rlo[3] = 0x8c081b40;
        ret = tc_call(0x8c081b40, &args);

        if (ret != 0 && rd32(r13 + 0x34) != 0) {
            args.r[0] = r13;
            ret = tc_call(0x8c05d050, &args);
            if (ret == 0) {
                flags = rd8(r13 + 0x30);
                wr8(r13 + 0x30, (u8)((flags & 0xf3) | 4));
            }

            /* mov.l @r15,r5; shll2 r5; bsr 0x8c05ce7c with r4 = r13 */
            args.r[0] = r13;
            args.r[1] = rd32(0x8cffdff4) << 2;
            sh4_set_r(14, sh4_r(14));
            (void)tc_call(0x8c05ce7c, &args);
            return 1;
        }
    }
    return 0;
}
