#include "tc_rt.h"

/* bsr 0x8c029f4e: r4 = a, r5 = b, returns r0. */
static u32 call_f4e(u32 a, u32 b)
{
    TcArgs args = { { a, b, 0, 0 }, { 0 } };
    return tc_call(0x8c029f4e, &args);
}

/* bsr 0x8c029f9a: r4 = a, r5 = b, r6 = c. */
static void call_f9a(u32 a, u32 b, u32 c)
{
    TcArgs args = { { a, b, c, 0 }, { 0 } };
    (void)tc_call(0x8c029f9a, &args);
}

void fn_8c02a02c(void)
{
    u32 i = 1;      /* r11 */
    u32 j = 0;      /* r13 */
    u32 k = 0;
    u32 r4 = 0;
    u32 cnt4 = 0;   /* r8 */
    u32 cnt5 = 0;   /* r10 */
    u32 cnt28 = 0;  /* [sp+0] */
    u32 cnt24 = 0;  /* [sp+4] */
    u32 snap;       /* [sp+8] */
    u32 mask = 0;

    snap = rd16(0x8c0a5a5c);
    do {
        mask = (u32)1 << ((i - 1) & 31);
        if ((mask & rd16(0x8c0a5a5c)) != 0) {
            cnt4 = 0;
            j = 1;
            cnt28 = 0;
            cnt5 = 0;
            do {
                for (k = 0; k < 4; k++) {
                    r4 = call_f4e(i, j);
                    if (r4 != 0) {
                        cnt4++;
                    }
                    if ((s32)r4 > 1) {
                        cnt5++;
                    }
                    if ((s32)r4 > 2) {
                        cnt28++;
                    }
                    j++;
                }
            } while (j < 3);
            while (j < 7) {
                r4 = call_f4e(i, j);
                if (r4 != 0) {
                    cnt4++;
                }
                if ((s32)r4 > 1) {
                    cnt5++;
                }
                j++;
                if ((s32)r4 > 2) {
                    cnt28++;
                }
            }
            if (cnt5 >= 6) {
                cnt24++;
            }
            if (cnt4 == 2) {
                if ((s32)cnt5 > 0) {
                    call_f9a(i, 3, 1);
                    call_f9a(i, 4, 1);
                }
            } else if (cnt4 == 4) {
                if ((s32)cnt5 > 1) {
                    call_f9a(i, 5, 1);
                    call_f9a(i, 6, 1);
                }
            } else if (cnt4 == 6 || cnt4 == 7) {
                if (i < 7 && (s32)cnt5 > 2) {
                    call_f9a(i + 1, 1, 1);
                    call_f9a(i + 1, 2, 1);
                }
                if (i == 7 && (s32)cnt5 > 2) {
                    call_f9a(i + 1, 1, 1);
                }
                if ((s32)cnt28 > 3) {
                    call_f9a(i, 7, 1);
                }
            }
        }
        i++;
    } while (i < 8);

    if (cnt24 >= 7) {
        call_f9a(9, 1, 1);
    }
    if (snap != (u32)rd16(0x8c0a5a5c)) {
        wr32(0x8c0a60f0, 1u);
    }
}
