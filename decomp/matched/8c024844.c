#include "tc_rt.h"

static void call_8c04c024(u32 r4, u32 r5)
{
    TcArgs args = {{0, 0, 0, 0}, {0}};

    args.r[0] = r4;
    args.r[1] = r5;
    (void)tc_call(0x8c04c024u, &args);
}

void fn_8c024844(void)
{
    u32 r1;
    u32 r2;

    /* entry: r2 = *B - *A; *B = r2; loop while r2 > 0 */
    r2 = rd32(0x8c0d20c0u);
    r2 = r2 - rd32(0x8c0d20c4u);
    wr32(0x8c0d20c0u, r2);

    if ((s32)r2 > 0) {
        do {
            /* *A = *A - 2; if (*A < 1) *A = 1 */
            r1 = rd32(0x8c0d20c4u);
            r1 = r1 - 2u;
            wr32(0x8c0d20c4u, r1);
            if (!((s32)r1 >= 1)) {
                wr32(0x8c0d20c4u, 1u);
            }

            /* if (*B < 0) *B = 0 */
            if ((s32)rd32(0x8c0d20c0u) < 0) {
                wr32(0x8c0d20c0u, 0u);
            }

            /* call 8c04c024(0, *B) */
            call_8c04c024(0u, rd32(0x8c0d20c0u));

            /* *B = *B - *A; loop while *B > 0 */
            r2 = rd32(0x8c0d20c0u);
            r2 = r2 - rd32(0x8c0d20c4u);
            wr32(0x8c0d20c0u, r2);
        } while ((s32)r2 > 0);
    }

    /* tail: call 8c04c024(0, 1); call 8c04c024(0, 0); *B = 0 */
    call_8c04c024(0u, 1u);
    call_8c04c024(0u, 0u);
    wr32(0x8c0d20c0u, 0u);
}
