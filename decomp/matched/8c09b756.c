#include "tc_rt.h"

u32 fn_8c09b756(s32 param_1)
{
    TcArgs a = {0};
    TcArgs c = {0};
    TcArgs d = {0};
    u32 r14 = (u32)param_1;
    u32 r13;
    u32 p;
    u32 q;
    u32 r1;
    u32 r2;
    u32 k;
    u32 v;
    u32 m;
    u32 t;
    u32 zz;
    u32 cur;
    u32 rr;
    s32 iVar1;
    s32 sx;

    a.r[0] = (u32)param_1;
    a.r[1] = 0xa0000109u;
    iVar1 = (s32)tc_call(0x8c09b3b0u, &a);
    if (iVar1 < 0) {
        return 0xffffffffu;
    }
    if (iVar1 == 0) {
        return 0u;
    }

    /* block 1 */
    p = rd32(r14 + 0x1044u);
    wr32(r14 + 0x1044u, p + 1u);
    q = rd32(r14 + 0x10fcu);
    wr32(r14 + 0x10fcu, q + 1u);
    r1 = r14 + 0x10f8u + (q & 3u);
    r2 = (u32)rd8(p) ^ (u32)rd8(r1);
    wr32(r14 + 0x2a0u, r2);

    /* block 2 */
    p = rd32(r14 + 0x1044u);
    wr32(r14 + 0x1044u, p + 1u);
    r1 = r14 + 0x10f8u;
    q = rd32(r14 + 0x10fcu);
    wr32(r14 + 0x10fcu, q + 1u);
    r2 = (u32)rd8(p) ^ (u32)rd8(r1 + (q & 3u));
    wr16(r14 + 0x54u, (u16)r2);
    v = (u32)rd16(r14 + 0x54u);
    wr32(r14 + 0x108cu, v + 1u);

    /* block 3 */
    p = rd32(r14 + 0x1044u);
    wr32(r14 + 0x1044u, p + 1u);
    r1 = r14 + 0x10f8u;
    q = rd32(r14 + 0x10fcu);
    wr32(r14 + 0x10fcu, q + 1u);
    r2 = (u32)rd8(p) ^ (u32)rd8(r1 + (q & 3u));
    wr16(r14 + 0x56u, (u16)r2);
    m = (u32)(s32)(s16)rd16(r14 + 0x56u);
    t = (u32)rd8(r14 + 0x59u) + 1u;
    r13 = m * 8u + t * 4u;
    zz = rd32(r14 + 0x2a0u);
    r13 = r13 * zz;
    k = rd32(r14 + 0x108cu);
    cur = rd32(r14 + 0x10a4u);
    r13 = r13 + k * 8u + k * 2u;

    if ((s32)r13 > (s32)cur) {
        if (rd32(r14 + 0x10a0u) != 0u) {
            c.r[0] = rd32(r14 + 0x10a0u);
            tc_call(0x8c04c1beu, &c);
        }
        sx = (s32)r13 + 7;
        if (sx < 0) {
            sx = (s32)r13 + 14;
        }
        d.r[0] = (u32)(sx >> 3);
        d.r[1] = 8u;
        d.r[2] = 0u;
        rr = tc_call(0x8c04c18cu, &d);
        wr32(r14 + 0x10a0u, rr);
        if (rd32(r14 + 0x10a0u) == 0u) {
            wr32(r14 + 0x10a4u, 0u);
            return 0xfffffffeu;
        }
        wr32(r14 + 0x10a4u, r13);
    }

    /* LAB_890 */
    v = rd32(r14 + 0x10a0u);
    wr32(r14 + 0x1080u, v);
    k = rd32(r14 + 0x108cu);
    r13 = r13 - k * 2u;
    v = rd32(r14 + 0x10a0u) + r13;
    wr32(r14 + 0x2bcu, v);
    wr32(r14 + 0x2c0u, v);
    k = rd32(r14 + 0x108cu);
    r13 = r13 - k * 8u;
    v = rd32(r14 + 0x10a0u) + r13;
    wr32(r14 + 0x105cu, v);
    m = (u32)(s32)(s16)rd16(r14 + 0x56u);
    zz = rd32(r14 + 0x2a0u);
    r13 = r13 - (m * zz) * 8u;
    r13 = r13 + rd32(r14 + 0x10a0u);
    wr32(r14 + 0x1088u, r13);
    return 0u;
}
