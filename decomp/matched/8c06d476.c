#include "tc_rt.h"

/* Call 0x8c049e1c with r4..r7 set as the original has them at the jsr. */
static void call_8c049e1c(u32 a0, u32 a1, u32 a2, u32 a3)
{
    TcArgs args = { { a0, a1, a2, a3 }, { 0 }, { 0 }, { 0 } };
    (void)tc_call(0x8c049e1cu, &args);
}

void fn_8c06d476(s32 param_1, s32 param_2, s32 param_3, s32 param_4)
{
    u32 a = (u32)param_1;   /* r11 */
    u32 b = (u32)param_2;   /* [r15+4] */
    u32 c = (u32)param_3;   /* [r15] */
    u32 d = (u32)param_4;   /* r12 */
    u32 r10;
    u32 r13;
    u32 r12;
    u32 r3;

    r10 = (u32)rd16(a + 0x248u);
    r3 = rd32(a + 0x248u) + d;
    r13 = 0x10000u - r10;
    wr32(a + 0x248u, r3);
    if ((s32)d < (s32)r13) {
        r13 = d;
    }

    r12 = d - r13;
    r13 = r13 + r13;
    r10 = r10 + r10;
    call_8c049e1c(rd32(a + 0x23cu) + r10, b, r13, d);

    if (rd32(a + 0x240u) != 0u) {
        call_8c049e1c(rd32(a + 0x240u) + r10, c, r13, d);
    }

    if (r12 != 0u) {
        r12 = r12 + r12;
        call_8c049e1c(rd32(a + 0x23cu), b + r13, r12, d);
        if (rd32(a + 0x240u) != 0u) {
            call_8c049e1c(rd32(a + 0x240u), c + r13, r12, d);
        }
    }
}
