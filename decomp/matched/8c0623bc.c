#include "tc_rt.h"

/* |x| as used by fabs in the original; only feeds a comparison. */
static f32 abs_f32(f32 x)
{
    return (x < 0.0f) ? -x : x;
}

u32 fn_8c0623bc(u32 param_r4, u32 param_r6, u32 param_r5)
{
    u32 p = param_r4;
    TcArgs args = { { p + 0x18u, param_r5, 0u, 0u }, { 0.0f } };
    f32 fr0;
    f32 c;
    f32 m0c, m10, m14, m18, m1c, m20;
    f32 n0, n4, n8;

    /* 8c0623d8: jsr 8c061344(r4 = p + 0x18, r5 = param_r5) */
    (void)tc_call(0x8c061344u, &args);

    /* 8c0623e0: jsr 8c061344(r4 = p + 0x0c, r5 = param_r6) */
    args.r[0] = p + 0x0cu;
    args.r[1] = param_r6;
    (void)tc_call(0x8c061344u, &args);

    /* 8c0623e8: fr0 = jsr 8c0612cc(r4 = p + 0x18, r5 = p + 0x0c) */
    args.r[0] = p + 0x18u;
    args.r[1] = p + 0x0cu;
    fr0 = tc_callf(0x8c0612ccu, &args);

    /* 8c0623ec: fr3 = constant at 8c062580; test fr0 > fr3 */
    c = rdf32(0x8c062580u);

    if (fr0 > c) {
        /* 8c0623f4 */
        m18 = rdf32(p + 0x18u);
        m1c = rdf32(p + 0x1cu);
        m20 = rdf32(p + 0x20u);

        if (c > abs_f32(m1c)) {
            /* 8c06240c */
            wrf32(p + 0x08u, -m18);
            wrf32(p + 0x04u, 0.0f);
            wrf32(p + 0x00u, m20);
        } else {
            /* 8c062420 */
            wrf32(p + 0x08u, 0.0f);
            wrf32(p + 0x04u, m18);
            wrf32(p + 0x00u, -m1c);
        }
    } else {
        /* 8c062430 */
        m0c = rdf32(p + 0x0cu);
        m10 = rdf32(p + 0x10u);
        m14 = rdf32(p + 0x14u);
        m18 = rdf32(p + 0x18u);
        m1c = rdf32(p + 0x1cu);
        m20 = rdf32(p + 0x20u);

        {
            f32 w0 = (m10 * m20) - (m14 * m1c);
            f32 w4 = (m14 * m18) - (m0c * m20);
            f32 w8 = (m0c * m1c) - (m10 * m18);

            wrf32(p + 0x08u, w8);
            wrf32(p + 0x04u, w4);
            wrf32(p + 0x00u, w0);
        }
    }

    /* 8c062466: jsr 8c0612f4(r4 = p, r5 = p) */
    args.r[0] = p;
    args.r[1] = p;
    (void)tc_call(0x8c0612f4u, &args);

    /* 8c062470 onward: reload everything from memory after the call */
    n0 = rdf32(p + 0x00u);
    n4 = rdf32(p + 0x04u);
    n8 = rdf32(p + 0x08u);
    m18 = rdf32(p + 0x18u);
    m1c = rdf32(p + 0x1cu);
    m20 = rdf32(p + 0x20u);

    {
        f32 t10 = m1c * n0;
        f32 t3 = m1c * n8;
        f32 t5 = m20 * n0;
        f32 t2 = m20 * n4;
        f32 t9 = m18 * n4;
        f32 t3b = m18 * n8;

        wrf32(p + 0x14u, t9 - t10);
        wrf32(p + 0x10u, t5 - t3b);
        wrf32(p + 0x0cu, t3 - t2);
    }

    /* 8c0624a4: r0 = r10 = p */
    return p;
}
