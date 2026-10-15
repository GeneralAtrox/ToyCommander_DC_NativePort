#include "tc_rt.h"

f32 sqrtf(f32 x);

static u32 call_r(u32 target, u32 r4, u32 r5)
{
    TcArgs a = { { r4, r5, 0, 0 }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    return tc_call(target, &a);
}

static f32 callf_r(u32 target, u32 r4, u32 r5)
{
    TcArgs a = { { r4, r5, 0, 0 }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    return tc_callf(target, &a);
}

u32 fn_8c03482c(u32 param_1)
{
    f32 s;
    f32 s2;
    f32 r1;
    f32 r2;
    f32 r4f;
    f32 r5f;
    f32 r6f;

    call_r(0x8c0347e4, param_1 + 0xb4, 0);
    call_r(0x8c0347e4, param_1 + 0xcc, 0);
    call_r(0x8c0347e4, param_1 + 0xc0, 0);
    call_r(0x8c0347e4, param_1 + 0x9c, 0);
    call_r(0x8c0347e4, param_1 + 0xa8, 0);

    s = sqrtf(rdf32(0x8c0a76cc));

    if ((f32)(s32)rd32(param_1 + 0x10c) * s > rdf32(0x8c034958)) {
        r1 = callf_r(0x8c0612e4, param_1 + 0xb4, 0);
        if (rdf32(0x8c034960) > r1) {
            r2 = callf_r(0x8c0612cc, param_1 + 0xb4, param_1 + 0xc0);
            if (!(0.0f > r2)) {
                call_r(0x8c0347c8, param_1, 0);
                return 1;
            }
        }
    }

    if ((f32)(s32)rd32(param_1 + 0x10c) * s > rdf32(0x8c034968)) {
        call_r(0x8c0347c8, param_1, 0);
        return 1;
    }

    s2 = callf_r(0x8c0611c8, 0x200, 0);
    r4f = callf_r(0x8c061378, param_1 + 0x24, param_1 + 0xe8);

    if (!(r4f > rdf32(0x8c034974))) {
        r5f = callf_r(0x8c0612cc, param_1, param_1 + 0xf4);
        if (r5f > s2) {
            r6f = callf_r(0x8c0612cc, param_1 + 0xc, param_1 + 0x100);
            if (r6f > s2) {
                wr32(param_1 + 0x10c, rd32(param_1 + 0x10c) + 1);
                return 0;
            }
        }
    }

    wr32(param_1 + 0xe8, rd32(param_1 + 0x24));
    wr32(param_1 + 0xec, rd32(param_1 + 0x28));
    wr32(param_1 + 0xf0, rd32(param_1 + 0x2c));
    wr32(param_1 + 0xf4, rd32(param_1 + 0x00));
    wr32(param_1 + 0xf8, rd32(param_1 + 0x04));
    wr32(param_1 + 0xfc, rd32(param_1 + 0x08));
    wr32(param_1 + 0x100, rd32(param_1 + 0x0c));
    wr32(param_1 + 0x104, rd32(param_1 + 0x10));
    wr32(param_1 + 0x108, rd32(param_1 + 0x14));
    wr32(param_1 + 0x10c, 0);
    return 0;
}
