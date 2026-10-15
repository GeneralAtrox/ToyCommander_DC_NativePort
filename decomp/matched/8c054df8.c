#include "tc_rt.h"

static f32 tc_fabs(f32 x)
{
    if (x < 0.0f) {
        return -x;
    }
    return x;
}

void fn_8c054df8(void)
{
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    f32 c1 = 0.0f;
    f32 c2 = 1.0f;
    f32 c3 = 0.5f;
    u32 base = 0x8c0fd7c8u;
    u32 elem;
    s32 idx;
    u32 indirect_target;
    u32 flags;
    u32 w0;
    f32 fv;
    f32 fr0;
    f32 fr4;
    f32 gbv;
    f32 prod;
    f32 t;
    f32 local_l;
    f32 ret_f;
    f32 fa4;

    wr32(0x8c0fc48cu, 0u);
    if (rd32(0x8c0a77f8u) == 0u) {
        return;
    }
    wr32(0x8c0fc4d8u, 0xffffffffu);

    indirect_target = rd32(0x8c0fd7c0u);
    if (indirect_target != 0u) {
        args.r[0] = 0x8c0fc5dcu;
        (void)tc_call(indirect_target, &args);
    }
    (void)tc_call(0x8c066adau, &args);

    idx = 3;
    elem = base + 0x90u;
    do {
        if ((rd32(elem + 0x28u) & 0x80000000u) == 0u) {
            wr32(0x8c0fc4d8u, (u32)idx);
            break;
        }
        idx = idx - 1;
        elem = elem - 0x30u;
    } while (idx >= 0);
    if ((s32)rd32(0x8c0fc4d8u) < 0) {
        return;
    }

    if ((rd8(elem) & 0x40u) != 0u) {
        fv = rdf32(0x8c0a7804u);
        fv = fv - 1.0f;
        wrf32(0x8c0a7804u, fv);
    }
    if ((rd8(elem) & 0x80u) != 0u) {
        fv = rdf32(0x8c0a7804u);
        fv = fv + 1.0f;
        wrf32(0x8c0a7804u, fv);
    }
    if ((rd8(elem) & 0x10u) != 0u) {
        fv = rdf32(0x8c0a7808u);
        fv = fv - 1.0f;
        wrf32(0x8c0a7808u, fv);
    }
    if ((rd8(elem) & 0x20u) != 0u) {
        fv = rdf32(0x8c0a7808u);
        fv = fv + 1.0f;
        wrf32(0x8c0a7808u, fv);
    }

    fr4 = 0.0f;
    if (tc_fabs(rdf32(elem + 0xCu)) > c1) {
        fr4 = rdf32(elem + 0xCu);
        fr4 = fr4 * c2;
    }
    fr0 = fr4;
    if (tc_fabs(rdf32(elem + 0x10u)) > c1) {
        fv = rdf32(elem + 0x10u);
        fv = fv * c2;
        local_l = fv;
    } else {
        local_l = 0.0f;
    }

    fv = rdf32(0x8c0a7804u);
    gbv = rdf32(0x8c0a76ccu);
    prod = fr0 * gbv;
    fv = prod + fv;
    wrf32(0x8c0a7804u, fv);

    fv = fv - rdf32(0x8c0a780cu);
    t = rdf32(0x8c0a7814u);
    t = t + fv;
    wrf32(0x8c0a7814u, t);
    fv = rdf32(0x8c0a7804u);
    if (0.0f > fv) {
        wrf32(0x8c0a7804u, 0.0f);
    }

    t = rdf32(0x8c0fc430u);
    t = t - 1.0f;
    fv = rdf32(0x8c0a7804u);
    if (fv > t) {
        wrf32(0x8c0a7804u, t);
    }

    fv = rdf32(0x8c0a7804u);
    fv = fv + c3;
    args.fr[0] = fv;
    ret_f = tc_callf(0x8c068140u, &args);

    wrf32(0x8c0a7804u, ret_f);
    wrf32(0x8c0a780cu, ret_f);
    gbv = rdf32(0x8c0a76ccu);
    prod = gbv * local_l;
    fa4 = rdf32(0x8c0a7808u);
    fa4 = fa4 - prod;
    wrf32(0x8c0a7808u, fa4);
    t = fa4 - rdf32(0x8c0a7810u);
    fv = rdf32(0x8c0a7818u);
    fv = fv + t;
    wrf32(0x8c0a7818u, fv);

    fa4 = rdf32(0x8c0a7808u);
    if (0.0f > fa4) {
        wrf32(0x8c0a7808u, 0.0f);
    }

    t = rdf32(0x8c0fc434u);
    t = t - 1.0f;
    fa4 = rdf32(0x8c0a7808u);
    if (fa4 > t) {
        wrf32(0x8c0a7808u, t);
    }

    fv = rdf32(0x8c0a7808u);
    fv = fv + c3;
    args.fr[0] = fv;
    ret_f = tc_callf(0x8c068140u, &args);

    wrf32(0x8c0a7808u, ret_f);
    wrf32(0x8c0a7810u, ret_f);

    w0 = rd32(elem);
    if ((w0 & 0x20004u) != 0u) {
        wr32(0x8c0fc48cu, 1u);
    }
    w0 = rd32(elem);
    if ((w0 & 0x10002u) != 0u) {
        flags = rd32(0x8c0fc48cu);
        wr32(0x8c0fc48cu, flags | 2u);
    }
    w0 = rd32(elem);
    if ((w0 & 0x600u) != 0u) {
        flags = rd32(0x8c0fc48cu);
        wr32(0x8c0fc48cu, flags | 4u);
    }
}
