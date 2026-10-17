#include "tc_rt.h"

s32 fn_8c06de7c(u32 param_1)
{
    /* r15 at entry is 0x8cffe000; the original stores r4 at @r15 after
     * pushing r14, r13, r12 and PR and subtracting 4 more (frame slot = r15 - 20). */
    u32 frame = 0x8cffe000u - 20u;
    u32 r5 = 0x8c0a8978u;          /* table of flags (8 words) */
    u32 r12 = r5 + 0x20u;          /* end of flag table */
    u32 r14 = r5;                  /* flag pointer */
    u32 r13 = 0x8c0a8958u;         /* table of function pointers (8 words) */
    u32 r4 = 0;
    TcArgs args = {0};

    wr32(frame, param_1);

    if (r14 < r12) {
        do {
            u32 r2 = rd32(r14);
            u32 fp;
            u32 r0;
            if (r2 == 0) {
                break;
            }
            fp = rd32(r13);
            args.r[0] = rd32(frame);
            args.r[1] = r5;
            args.r[2] = 0;
            args.r[3] = 0;
            r0 = tc_call(fp, &args);
            r4 = r0;
            if (r0 != 0) {
                break;
            }
            r14 += 4u;
            r13 += 4u;
        } while (r14 < r12);
    }

    if (r4 != 0) {
        u8 b = rd8(r4 + 7u);
        wr8(r4 + 7u, (u8)(b | 0x80u));
    }

    return (s32)r4;
}
