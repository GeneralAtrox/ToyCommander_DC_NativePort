#include "tc_rt.h"

static void zero_args(TcArgs *a)
{
    int i;
    for (i = 0; i < 4; i++) {
        a->r[i] = 0;
        a->rlo[i] = 0;
    }
    for (i = 0; i < 8; i++) {
        a->fr[i] = 0.0f;
        a->s[i] = 0;
    }
}

void fn_8c07f5c0(u32 param_2, u32 param_3, u32 param_4, u32 param_5)
{
    TcArgs a;
    u32 frame = 0x8cffdfe4u; /* r15 at entry (0x8cffe000) minus 28 bytes of frame */
    f32 r280;
    f32 r208;
    f32 q;
    u32 t0;
    u32 t1;
    u32 t2;

    zero_args(&a);

    wr32(frame + 12u, param_3);
    wr32(frame + 4u, param_5);

    /* call 0x8c063588(r4 = param_5) */
    a.r[0] = param_5;
    (void)tc_call(0x8c063588u, &a);

    /* call 0x8c063606(r4 = param_4) */
    zero_args(&a);
    a.r[0] = param_4;
    (void)tc_call(0x8c063606u, &a);

    /* call 0x8c061280(r4 = param_3, r5 = param_4) -> fr0 */
    zero_args(&a);
    a.r[0] = param_3;
    a.r[1] = param_4;
    r280 = tc_callf(0x8c061280u, &a);
    wrf32(frame, r280);

    if (r280 > 0.0f) {
        /* call 0x8c061208() -> fr0 */
        zero_args(&a);
        r208 = tc_callf(0x8c061208u, &a);
        wrf32(frame + 8u, r208);

        if (r208 > r280) {
            q = r280 / r208;

            /* call 0x8c0635e0(fr4 = q) */
            zero_args(&a);
            a.fr[0] = q;
            (void)tc_call(0x8c0635e0u, &a);

            /* call 0x8c0635e8(r4 = param_4) */
            zero_args(&a);
            a.r[0] = param_4;
            (void)tc_call(0x8c0635e8u, &a);

            /* tail call 0x8c0635b8(r4 = param_2) */
            zero_args(&a);
            a.r[0] = param_2;
            (void)tc_call(0x8c0635b8u, &a);
            return;
        }

        /* copy 12 bytes from *param_5 to *param_2 */
        t0 = rd32(param_5);
        t1 = rd32(param_5 + 4u);
        wr32(param_2, t0);
        wr32(param_2 + 4u, t1);
        t2 = rd32(param_5 + 8u);
        wr32(param_2 + 8u, t2);
        return;
    }

    /* copy 12 bytes from *param_4 to *param_2 */
    t0 = rd32(param_4);
    t1 = rd32(param_4 + 4u);
    wr32(param_2, t0);
    wr32(param_2 + 4u, t1);
    t2 = rd32(param_4 + 8u);
    wr32(param_2 + 8u, t2);
}
