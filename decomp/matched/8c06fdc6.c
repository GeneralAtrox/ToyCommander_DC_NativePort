#include "tc_rt.h"

void fn_8c06fdc6(u32 param_1, u32 param_2, u32 param_3)
{
    u32 r0v;
    u32 r1v;
    u32 r2v;
    u32 p;
    u32 p_cur;
    u32 q;
    u32 a;
    u32 b;
    u32 t;
    u32 m;
    u32 v;
    TcArgs args = { 0 };

    /* xor the global at 0x8c110d38 with 1 */
    wr32(0x8c110d38u, rd32(0x8c110d38u) ^ 1u);

    /* copy 16 bytes from param_2 to the block that *(0x8c110d28) points at */
    r2v = rd32(param_2);
    p = rd32(0x8c110d28u);
    r1v = rd32(param_2 + 4u);
    wr32(p, r2v);
    wr32(p + 4u, r1v);
    r2v = rd32(param_2 + 8u);
    r1v = rd32(param_2 + 12u);
    wr32(p + 8u, r2v);
    wr32(p + 12u, r1v);

    /* rotate the pointer globals 0x8c110d28 / 0x8c110d2c / 0x8c110d30 */
    p_cur = rd32(0x8c110d28u);
    q = rd32(0x8c110d2cu);
    wr32(0x8c110d28u, q);
    r2v = rd32(0x8c110d30u);
    wr32(0x8c110d2cu, r2v);
    wr32(0x8c110d30u, p_cur);

    /* rotate the pointer globals 0x8c110cf0 / 0x8c110cec / 0x8c110cf4 */
    a = rd32(0x8c110cf0u);
    b = rd32(0x8c110cecu);
    wr32(0x8c110cecu, a);
    r2v = rd32(0x8c110cf4u);
    wr32(0x8c110cf0u, r2v);
    wr32(0x8c110cf4u, b);

    /* copy 12 bytes from param_3 to the block at b, then param_1 at b+12 */
    r2v = rd32(param_3);
    r1v = rd32(param_3 + 4u);
    wr32(b, r2v);
    wr32(b + 4u, r1v);
    r2v = rd32(param_3 + 8u);
    wr32(b + 8u, r2v);
    r0v = rd32(0x8c110cf4u);
    wr32(r0v + 12u, param_1);

    /* mode computation on the global at 0x8c110d34 */
    p_cur = rd32(0x8c110d30u);
    t = rd32(0x8c110d34u);
    v = rd32(p_cur + 12u);
    m = t >> 1;
    if ((s32)v < 0) {
        m = m | 4u;
    }
    wr32(0x8c110d34u, m);

    if (m != 0u) {
        wr32(0x8c0a899cu, 0x8c06ff88u);
        return;
    }

    /* tail call 0x8c07579c(*(0x8c110d30), *(0x8c110cf4)) with r14 unchanged */
    args.r[0] = rd32(0x8c110d30u);
    args.r[1] = rd32(0x8c110cf4u);
    args.r[2] = m;
    args.r[3] = 0x8c110cecu;
    sh4_set_r(14, sh4_r(14));
    (void)tc_call(0x8c07579cu, &args);
    return;
}
