#include "tc_rt.h"

s32 fn_8c08d4ac(s32 param_1)
{
    TcArgs a;
    u32 p;
    u32 target;
    u32 v;
    s32 iv;
    int i;

    p = (u32)param_1;

    for (i = 0; i < 8; i++) {
        a.fr[i] = 0.0f;
        a.s[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        a.rlo[i] = 0;
    }

    /* mov.l r14,@-r15 */
    wr32(0x8cffdffcu, p);

    /* call 8c098ea0(1, 2, 1) */
    a.r[0] = 1;
    a.r[1] = 2;
    a.r[2] = 1;
    a.r[3] = 0;
    (void)tc_call(0x8c098ea0u, &a);

    /* jsr @(0x34,r14) with r4 = param_1 */
    target = rd32(p + 0x34u);
    a.r[0] = p;
    a.r[1] = 2;
    a.r[2] = 1;
    (void)tc_call(target, &a);

    /* call 8c0977dc(param_1) */
    a.r[0] = p;
    iv = (s32)tc_call(0x8c0977dcu, &a);
    if (iv < 0) {
        return iv;
    }

    wr32(p + 0x88u, 0);
    v = rd32(p + 0x8cu);
    if (v != 0) {
        a.r[0] = rd32(p + 0x8cu) + 0x20u;
        a.r[1] = 0;
        a.r[2] = 1;
        v = tc_call(0x8c04c164u, &a);
        wr32(p + 0x88u, v);
        v = rd32(p + 0x88u);
        wr32(p + 0x210u, (v + 0x1fu) & 0xffffffe0u);
    }

    wr32(p + 0x1c4u, 0x7dbu);
    return 0x7db;
}
