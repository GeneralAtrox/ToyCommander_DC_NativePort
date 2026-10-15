#include "tc_rt.h"

u32 fn_8c038d5a(s32 param_r4, u32 param_r5)
{
    /* r15 after the prologue (frame base), as the harness places it. */
    const u32 sp = 0x8cffdfccu;
    const u32 p = (u32)param_r4;
    const u32 callee = 0x8c0612ccu;
    const u32 g = 0x8c0fd5bcu;
    TcArgs a = { { 0u, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    u32 src;   /* r9, walks the input array in the first pass */
    u32 cur;   /* r12 */
    u32 flag;  /* r10 */
    u32 idx;   /* r13 */
    u32 n;     /* r11 */
    u32 i;
    u32 outer; /* r8 */
    u32 base;
    u32 k;
    u32 s;
    s32 cnt;
    f32 f4;
    f32 f5;
    f32 f6;
    f32 f7;
    f32 f8;
    f32 f9;
    f32 res;

    wr32(sp, p);
    wr32(sp + 4u, param_r5);
    s = p + 4u;
    wr32(sp + 8u, s);

    src = param_r5;
    for (outer = 8u; outer > 0u; outer--) {
        n = rd32(p + 100u);
        idx = p + 104u;
        flag = p + 200u;
        cur = p + 300u;
        for (i = n; i > 0u; i--) {
            if (rd32(flag) != 0u) {
                k = rd32(idx);
                base = s + k * 12u;
                f8 = rdf32(src);
                f9 = rdf32(src + 4u);
                f5 = rdf32(src + 8u);
                f6 = rdf32(base);
                f7 = rdf32(base + 4u);
                f4 = rdf32(base + 8u);
                f8 = f8 - f6;
                f9 = f9 - f7;
                f5 = f5 - f4;
                wrf32(sp + 20u, f5);
                wrf32(sp + 16u, f9);
                wrf32(sp + 12u, f8);
                a.r[0] = cur;
                a.r[1] = sp + 12u;
                a.r[2] = base + 8u;
                a.r[3] = sp + 12u;
                a.fr[0] = f4;
                a.fr[1] = f5;
                a.fr[2] = f6;
                a.fr[3] = f7;
                a.fr[4] = f8;
                a.fr[5] = f9;
                res = tc_callf(callee, &a);
                if (res > 0.0f) {
                    return 0u;
                }
            }
            idx += 16u;
            flag += 4u;
            cur += 12u;
        }
        src += 12u;
    }

    cur = param_r5;
    for (outer = 8u; outer > 0u; outer--) {
        f9 = rdf32(cur);
        f8 = rdf32(cur + 4u);
        f5 = rdf32(cur + 8u);
        f7 = rdf32(g + 36u);
        f6 = rdf32(g + 40u);
        f4 = rdf32(g + 44u);
        f9 = f9 - f7;
        f8 = f8 - f6;
        f5 = f5 - f4;
        wrf32(sp + 20u, f5);
        wrf32(sp + 16u, f8);
        wrf32(sp + 12u, f9);
        flag = p + 228u;
        for (cnt = (s32)rd32(p + 224u); cnt > 0; cnt--) {
            a.r[0] = flag;
            a.r[1] = sp + 12u;
            a.r[2] = g + 44u;
            a.r[3] = sp + 12u;
            a.fr[0] = f4;
            a.fr[1] = f5;
            a.fr[2] = f6;
            a.fr[3] = f7;
            a.fr[4] = f8;
            a.fr[5] = f9;
            res = tc_callf(callee, &a);
            if (res > 0.0f) {
                return 0u;
            }
            flag += 12u;
        }
        cur += 12u;
    }
    return 1u;
}
