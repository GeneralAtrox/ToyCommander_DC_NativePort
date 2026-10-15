#include "tc_rt.h"

void fn_8c06fc8e(s32 param_r4)
{
    u32 p = (u32)param_r4;
    u32 i;
    u32 n;
    f32 v;
    TcArgs a;

    /* jsr 0x8c050fe8 (r4 = *(p+748), r5 = p) */
    a.r[0] = rd32(p + 748u);
    a.r[1] = p;
    a.r[2] = 0u;
    a.r[3] = 0u;
    tc_call(0x8c050fe8u, &a);

    i = 0u;
    n = rd32(p + 744u);
    if (i < n) {
        do {
            v = rdf32(p + 5220u + (i << 2));
            if (!(v == 0.0f)) {
                /* jsr 0x8c051134 (r4 = *(p+748), r5 = p, r6 = p+756+744*i, fr4 = v) */
                a.r[0] = rd32(p + 748u);
                a.r[1] = p;
                a.r[2] = p + 756u + 744u * i;
                a.r[3] = 0u;
                a.fr[0] = rdf32(p + 5220u + (i << 2));
                tc_call(0x8c051134u, &a);
            }
            i = i + 1u;
            n = rd32(p + 744u);
        } while (i < n);
    }
}
