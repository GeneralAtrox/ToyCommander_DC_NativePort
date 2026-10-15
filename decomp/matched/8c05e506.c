#include "tc_rt.h"

u32 fn_8c05e506(u32 param_1, u32 param_2, u32 param_3)
{
    TcArgs a = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    u32 sp = 0x8cffe000u - 228u;
    u32 b2;
    u32 b3;
    u32 t34;
    u32 t38;
    u32 t3c;
    u32 t1c;
    u32 t20;
    u32 t24;
    u32 t28;
    u32 t2c;
    u32 t30;
    u32 ret;

    wr32(sp, param_1);
    b3 = rd32(param_3) + 4u;
    b2 = rd32(param_2) + 4u;

    a.r[0] = sp + 0x5cu;
    a.r[1] = b2;
    a.r[2] = param_2 + 4u;
    tc_call(0x8c05d566u, &a);

    a.r[0] = sp + 0x50u;
    a.r[1] = b3;
    a.r[2] = param_3 + 4u;
    tc_call(0x8c05d566u, &a);

    a.fr[0] = rdf32(b2 + 0x0cu);
    a.fr[1] = rdf32(b3 + 0x0cu);
    a.r[0] = sp + 0x5cu;
    a.r[1] = sp + 0x50u;
    ret = tc_call(0x8c07eadc, &a);
    if (ret == 0u) {
        return 0u;
    }

    a.r[0] = sp + 0x5cu;
    a.r[1] = b2 + 0x10u;
    a.r[2] = param_2 + 4u;
    tc_call(0x8c05d566u, &a);

    a.r[0] = sp + 0x68u;
    a.r[1] = b2 + 0x1cu;
    a.r[2] = b2 + 0x40u;
    a.r[3] = sp + 0x5cu;
    tc_call(0x8c05d814u, &a);

    a.r[0] = sp + 0x5cu;
    a.r[1] = b3 + 0x10u;
    a.r[2] = param_3 + 4u;
    tc_call(0x8c05d566u, &a);

    a.r[0] = sp + 0x50u;
    a.r[1] = b3 + 0x1cu;
    a.r[2] = param_3 + 4u;
    tc_call(0x8c05d566u, &a);

    t34 = rd32(b2 + 0x34u);
    t38 = rd32(b2 + 0x38u);
    wr32(sp + 8u, t34);
    wr32(sp + 12u, t38);
    t3c = rd32(b2 + 0x3cu);
    wr32(sp + 16u, t3c);

    a.r[0] = sp + 0x14u;
    a.r[1] = b2 + 0x1cu;
    tc_call(0x8c05d532u, &a);

    a.r[0] = sp + 0x20u;
    a.r[1] = b2 + 0x28u;
    tc_call(0x8c05d532u, &a);

    t1c = rd32(b2 + 0x1cu);
    t20 = rd32(b2 + 0x20u);
    wr32(sp + 0x2cu, t1c);
    wr32(sp + 0x30u, t20);
    t24 = rd32(b2 + 0x24u);
    wr32(sp + 0x34u, t24);
    t28 = rd32(b2 + 0x28u);
    t2c = rd32(b2 + 0x2cu);
    wr32(sp + 0x38u, t28);
    wr32(sp + 0x3cu, t2c);
    t30 = rd32(b2 + 0x30u);
    wr32(sp + 0x40u, t30);

    a.r[0] = sp + 0x44u;
    a.r[1] = b2 + 0x34u;
    tc_call(0x8c05d532u, &a);

    wr32(sp - 4u, sp + 0x50u);
    wr32(sp + 4u, b3 + 0x28u);
    a.fr[1] = rdf32(b3 + 0x2cu);
    a.fr[0] = rdf32(b3 + 0x28u);
    a.r[0] = rd32(sp);
    a.r[1] = sp + 0x68u;
    a.r[2] = sp + 8u;
    a.r[3] = sp + 0x5cu;
    a.s[0] = rd32(sp - 4u);
    a.s[1] = rd32(sp);
    a.s[2] = rd32(sp + 4u);
    a.s[3] = rd32(sp + 8u);
    a.s[4] = rd32(sp + 12u);
    a.s[5] = rd32(sp + 16u);
    a.s[6] = rd32(sp + 20u);
    a.s[7] = rd32(sp + 24u);
    return tc_call(0x8c080098u, &a);
}
