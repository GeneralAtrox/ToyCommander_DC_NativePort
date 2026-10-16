#include "tc_rt.h"

void fn_8c0404a6(void)
{
    TcArgs a1 = {0};
    TcArgs a2 = {0};
    TcArgs a3 = {0};
    TcArgs a4 = {0};
    u32 sp = 0x8cffdfe8u;
    u32 p = 0;
    u32 cnt = 0;
    u32 i;
    u32 flag;
    f32 st_a;
    f32 st_b;
    f32 k1;
    f32 f4;
    f32 f5;
    f32 fa;
    f32 fb;
    u32 ret3;
    u32 m64;
    u32 m68;
    u32 m6c;
    u32 m70;
    u32 st0;
    u32 st4;
    u32 x;
    u32 y;
    u32 t;

    flag = rd32(0x8c0a5ac4u);
    if (flag == 0) {
        return;
    }

    for (i = 0; i < 4; i++) {
        u32 addr = 0x8c0d5904u + 620u * i;
        u32 v = rd32(addr);
        if ((v & 0xbu) == 0) {
            p = addr;
        } else {
            cnt++;
        }
    }
    if (cnt != 3) {
        return;
    }

    /* call 0x8c058466(m64, m68, m64 + m6c, m68 + m70) */
    m68 = rd32(p + 0x68u);
    st4 = m68;
    m70 = rd32(p + 0x70u);
    m64 = rd32(p + 0x64u);
    st0 = m64;
    m6c = rd32(p + 0x6cu);
    /* frame slots: @(4,r15) = m68, @(0,r15) = m64 */
    wr32(sp + 4u, st4);
    wr32(sp + 0u, st0);
    a1.r[0] = st0;
    a1.r[1] = st4;
    a1.r[2] = m64 + m6c;
    a1.r[3] = m68 + m70;
    (void)tc_call(0x8c058466u, &a1);

    /* stack slot @(8,r15) = (float)(2*m64 + m6c) * k1 */
    k1 = rdf32(0x8c0405bcu);
    x = rd32(p + 0x64u);
    y = rd32(p + 0x6cu);
    t = x + x + y;
    fa = (f32)(s32)t;
    fa = fa * k1;
    st_a = fa;
    wrf32(sp + 8u, st_a);

    /* stack slot @(0xc,r15) = (float)(2*m68 + m70) * k1 */
    x = rd32(p + 0x68u);
    y = rd32(p + 0x70u);
    t = x + x + y;
    fb = (f32)(s32)t;
    fb = fb * k1;
    st_b = fb;
    wrf32(sp + 0xcu, st_b);

    /* call 0x8c0292b0(sp + 8, 0xffb9bcdc, 0xff1031c9, 0xff04192e, f4, f5) */
    f5 = rdf32(0x8c0405ccu);
    f4 = rdf32(0x8c0405d0u);
    a2.r[0] = sp + 8u;
    a2.r[1] = 0xffb9bcdcu;
    a2.r[2] = 0xff1031c9u;
    a2.r[3] = 0xff04192eu;
    a2.fr[0] = f4;
    a2.fr[1] = f5;
    (void)tc_call(0x8c0292b0u, &a2);

    /* ret3 = call 0x8c040e98(0x4000000a) */
    a3.r[0] = 0x4000000au;
    ret3 = tc_call(0x8c040e98u, &a3);

    /* call 0x8c01575a(0x8c0c6c4c, ret3, @(8,r15), @(0xc,r15), rdf32(0x8c0405e4)) */
    a4.r[0] = 0x8c0c6c4cu;
    a4.r[1] = ret3;
    a4.fr[0] = rdf32(sp + 8u);
    a4.fr[1] = rdf32(sp + 0xcu);
    a4.fr[2] = rdf32(0x8c0405e4u);
    (void)tc_call(0x8c01575au, &a4);
}
