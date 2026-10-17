#include "tc_rt.h"

void fn_8c0993d8(s32 param_1)
{
    TcArgs a;
    u32 g;
    u32 h;

    /* jsr 8c04c1be with r4 = @(8,r14) */
    a.r[0] = rd32((u32)param_1 + 8u);
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0.0f;
    a.fr[1] = 0.0f;
    a.fr[2] = 0.0f;
    a.fr[3] = 0.0f;
    a.fr[4] = 0.0f;
    a.fr[5] = 0.0f;
    a.fr[6] = 0.0f;
    a.fr[7] = 0.0f;
    (void)tc_call(0x8c04c1beu, &a);

    /* r4 = 0x8c0b023c; r2 = @r4; if r2 == 0 goto LAB_8c099402 */
    g = rd32(0x8c0b023cu);
    if (g == 0) {
        goto LAB_8c099402;
    }
    /* LAB_8c0993ec: r3 = @r4; r2 = @(8,r3); if r2 == 0 goto LAB_8c099402 */
    g = rd32(0x8c0b023cu);
    h = rd32(g + 8u);
    if (h == 0) {
        goto LAB_8c099402;
    }

    /* LAB_8c0993f4: tail call 8c08ed9a(r14, 0, 0x1b0) */
    a.r[0] = (u32)param_1;
    a.r[1] = 0;
    a.r[2] = 0x1b0u;
    a.r[3] = 0;
    a.fr[0] = 0.0f;
    a.fr[1] = 0.0f;
    a.fr[2] = 0.0f;
    a.fr[3] = 0.0f;
    a.fr[4] = 0.0f;
    a.fr[5] = 0.0f;
    a.fr[6] = 0.0f;
    a.fr[7] = 0.0f;
    (void)tc_call(0x8c08ed9au, &a);
    return;

LAB_8c099402:
    /* tail call 8c04c1be(r14) */
    a.r[0] = (u32)param_1;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0.0f;
    a.fr[1] = 0.0f;
    a.fr[2] = 0.0f;
    a.fr[3] = 0.0f;
    a.fr[4] = 0.0f;
    a.fr[5] = 0.0f;
    a.fr[6] = 0.0f;
    a.fr[7] = 0.0f;
    (void)tc_call(0x8c04c1beu, &a);
    return;
}
