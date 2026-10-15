#include "tc_rt.h"

s32 fn_8c074884(u32 param_2, s32 param_3)
{
    u32 p = param_2;
    u32 k = (u32)param_3;
    u32 q = rd32(p + 4);
    s32 cnt;
    u32 t;
    u32 res;
    u32 n2;
    f32 f;
    TcArgs a = {0};
    TcArgs b = {0};

    if (q == 0) {
        return 0;
    }

    cnt = (s32)rd32(p);
    if (cnt > 0) {
        for (;;) {
            if (rd32(q + 0x24) == k) {
                return (s32)q;
            }
            cnt = cnt - 1;
            q = q + 0x28;
            if (!(cnt > 0)) {
                break;
            }
        }
    }

    if ((s32)rd32(p) >= 255) {
        return 0;
    }

    t = rd32(p + 8);
    if (t == 6) {
        a.r[0] = q;
        a.r[1] = rd32(p + 8);
        a.r[2] = k;
        res = tc_call(0x8c074596u, &a);
    } else {
        a.r[0] = q;
        a.r[1] = rd32(p + 8);
        a.r[2] = k;
        res = tc_call(0x8c074254u, &a);
    }

    if (res == 0) {
        return 0;
    }

    n2 = rd32(p) + 1u;
    wr32(p, n2);
    f = rdf32(p + 16);
    b.r[0] = q;
    b.fr[0] = f;
    (void)tc_callf(0x8c052426u, &b);
    return (s32)q;
}
