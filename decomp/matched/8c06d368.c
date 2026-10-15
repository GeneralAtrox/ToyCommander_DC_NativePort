#include "tc_rt.h"

s32 fn_8c06d368(u32 param_1)
{
    TcArgs args = {
        { 0u, 0u, 0u, 0u },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
        { 0u, 0u, 0u, 0u }
    };
    u32 r13;
    u32 r0;
    s32 r14;

    r13 = param_1;
    r14 = 0;

    /* 8c06d37c: jsr 8c08d3dc(r4 = 0) */
    args.r[0] = 0u;
    (void)tc_call(0x8c08d3dc, &args);

    do {
        /* 8c06d388: jsr 8c08d3ac() with r4 = r13 */
        args.r[0] = r13;
        r0 = tc_call(0x8c08d3ac, &args);

        /* 8c06d38e: jsr 8c08d638(r4 = r13, r5 = r0) */
        args.r[0] = r13;
        args.r[1] = r0;
        r0 = tc_call(0x8c08d638, &args);

        if (r0 != 0u) {
            if (r0 == 2002u) {
                /* goes to LAB_8c06d3c2 */
            } else if (r0 == 2012u) {
                /* 8c06d3ae: r14 = 1 */
                r14 = 1;
            } else if (r0 == 2014u) {
                /* 8c06d3b2: jsr 8c08d638(r4 = r13, r5 = 4), result unused */
                args.r[0] = r13;
                args.r[1] = 4u;
                (void)tc_call(0x8c08d638, &args);
            } else if ((s32)r0 < 0) {
                /* 8c06d3bc: cmp/pz r4 (r4 = r0), negative: r14 = -1 */
                r14 = -1;
            }
        }
    } while (r14 == 0);

    return r14;
}
