#include "tc_rt.h"

void fn_8c021474(s32 param_2)
{
    TcArgs a = { { 0u, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u } };
    u32 sp = 0x8cffdfecu;
    u32 p, a0, a1, obj, pp, base, q, x, v7, ty, k;
    s32 v;
    f32 f2, f3, f4;

    if (param_2 != 0) {
        p = (u32)param_2;
        if (param_2 == -1) {
            p = rd32(0x8c0a72bcu);
        }
        a0 = rd32(0x8c0c78a0u);
        a1 = rd32(a0 + 456u);
        obj = rd32(a1 + 4u * (p - 1u));
        pp = rd32(obj + 256u);
        v = (s32)rd32(pp);
        if (v > 9) {
            base = rd32(obj + 268u);
            wr32(base + 692u, 1u);
            wr32(base + 696u, 1u);
            wr32(base + 216u, rd32(base + 200u));
            wr32(base + 220u, rd32(base + 204u));
            wr32(base + 224u, rd32(base + 208u));
            f3 = rdf32(0x8c0215b8u);
            f2 = rdf32(base + 212u);
            f2 = f2 * f3;
            wrf32(base + 228u, f2);
            wr32(base + 232u, 0u);
            wr32(obj + 100u, rd32(obj + 100u) & 0xfffe7fffu);

            /* call 0x8c01479e(base + 372) */
            a.r[0] = base + 372u;
            for (k = 0u; k < 8u; k++) {
                a.s[k] = rd32(sp + 4u * k);
            }
            (void)tc_call(0x8c01479eu, &a);

            /* call 0x8c014bd8(base + 552, 0, v7, v7), with v7 stored on the stack at @r15 */
            wr32(base + 548u, rd32(base + 544u));
            v7 = rd32(base + 548u);
            wr32(sp, v7);
            a.r[0] = base + 552u;
            a.r[1] = 0u;
            a.r[2] = v7;
            a.r[3] = v7;
            for (k = 0u; k < 8u; k++) {
                a.s[k] = rd32(sp + 4u * k);
            }
            (void)tc_call(0x8c014bd8u, &a);

            wr32(base + 256u, rd32(base + 252u));
            wr32(base + 576u, 0xffffffffu);

            /* loop at 0x8c021528: four unrolled entry blocks, r5 = 0..3.
             * Block 1 (r5 = 0) never updates the counter at base+576 (cmp/pl r5 is false). */
            q = base + 580u;
            if (rd32(q) != 0u) {
                wr32(q + 16u, rd32(q + 4u));
                wr32(q + 20u, rd32(q + 8u));
            }
            q += 28u;
            if (rd32(q) != 0u) {
                if ((s32)rd32(base + 576u) == -1) {
                    wr32(base + 576u, 1u);
                }
                wr32(q + 16u, rd32(q + 4u));
                wr32(q + 20u, rd32(q + 8u));
            }
            q += 28u;
            if (rd32(q) != 0u) {
                if ((s32)rd32(base + 576u) == -1) {
                    wr32(base + 576u, 2u);
                }
                wr32(q + 16u, rd32(q + 4u));
                wr32(q + 20u, rd32(q + 8u));
            }
            q += 28u;
            if (rd32(q) != 0u) {
                if ((s32)rd32(base + 576u) == -1) {
                    wr32(base + 576u, 3u);
                }
                wr32(q + 16u, rd32(q + 4u));
                wr32(q + 20u, rd32(q + 8u));
            }

            /* call 0x8c034768(x + 0x54), with x stored on the stack at @r15 */
            x = rd32(obj + 264u);
            wr32(sp, x);
            a.r[0] = x + 84u;
            for (k = 0u; k < 8u; k++) {
                a.s[k] = rd32(sp + 4u * k);
            }
            (void)tc_call(0x8c034768u, &a);

            pp = rd32(obj + 256u);
            ty = rd32(pp);
            /* fldi0 fr4 (in the delay slot of bf/s) */
            f4 = 0.0f;
            if (ty == 10u) {
                x = rd32(obj + 264u);
                wrf32(x + 320u, f4);
                wrf32(x + 312u, f4);
                wrf32(x + 316u, f4);
            } else if (ty == 11u) {
                x = rd32(obj + 264u);
                wrf32(x + 324u, f4);
                wrf32(x + 328u, f4);
                wrf32(x + 320u, f4);
                wr32(obj + 100u, rd32(obj + 100u) | 0x20000u);
                /* call 0x8c03c854(x) */
                a.r[0] = x;
                for (k = 0u; k < 8u; k++) {
                    a.s[k] = rd32(sp + 4u * k);
                }
                (void)tc_call(0x8c03c854u, &a);
            } else if (ty == 12u) {
                x = rd32(obj + 264u);
                wrf32(x + 308u, f4);
                wrf32(x + 316u, f4);
                wrf32(x + 312u, f4);
            }

            x = rd32(base + 320u);
            if (x != 0u) {
                wr32(x + 332u, 0u);
            }
        }
    }
}
