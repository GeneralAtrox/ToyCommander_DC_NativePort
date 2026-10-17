#include "tc_rt.h"

u32 fn_8c098ea0(s32 param_1, s32 param_2, s32 param_3)
{
    /* Original frame: entry r15 = 0x8cffe000; 7 pushes (28 bytes) then add #-8 -> r15 = 0x8cffdfdc.
     * Locals: @(0,r15) = FRAME_F, @(4,r15) = FRAME_F+4. */
    const u32 FRAME_F = 0x8cffdfdcu;
    const u32 GLOBAL_G = 0x8c0b023cu;
    TcArgs a;
    u32 p1 = (u32)param_1;
    u32 p2 = (u32)param_2;
    u32 p3 = (u32)param_3;
    u32 pret;
    u32 x;
    u32 r164;
    u32 q;

    a.r[0] = 0;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0.0f;
    a.fr[1] = 0.0f;
    a.fr[2] = 0.0f;
    a.fr[3] = 0.0f;
    a.fr[4] = 0.0f;
    a.fr[5] = 0.0f;
    a.fr[6] = 0.0f;
    a.fr[7] = 0.0f;
    a.s[0] = 0;
    a.s[1] = 0;
    a.s[2] = 0;
    a.s[3] = 0;
    a.s[4] = 0;
    a.s[5] = 0;
    a.s[6] = 0;
    a.s[7] = 0;
    a.rlo[0] = 0;
    a.rlo[1] = 0;
    a.rlo[2] = 0;
    a.rlo[3] = 0;

    /* call 0x8c04c18c(1, 0x18, 0) */
    a.r[0] = 1u;
    a.r[1] = 0x18u;
    a.r[2] = 0u;
    pret = tc_call(0x8c04c18cu, &a);

    /* bt/s: delay slot stores r0 to the global, always */
    wr32(GLOBAL_G, pret);
    if (pret == 0u) {
        return 0xffffffffu;
    }

    /* LAB_8c098eca: frame locals */
    wr32(FRAME_F + 4u, 2000u * p1);
    wr32(FRAME_F, 24u * p2);
    x = 2000u * p1 + 24u * p2 + 432u * p3;

    if (x == 0u) {
        /* LAB_8c098eee */
        wr32(pret + 0xcu, p2);
        q = rd32(GLOBAL_G);
        wr32(q + 0x10u, p1);
        q = rd32(GLOBAL_G);
        wr32(q + 0x14u, p3);
        return 0u;
    }

    /* LAB_8c098efa: call 0x8c04c164(x, 0) */
    a.r[0] = x;
    a.r[1] = 0u;
    r164 = tc_call(0x8c04c164u, &a);
    wr32(pret, r164);

    q = rd32(GLOBAL_G);
    if (rd32(q) == 0u) {
        /* LAB_8c098f40 */
        wr32(q + 0x14u, 0u);
        wr32(q + 0x10u, 0u);
        wr32(q + 0xcu, 0u);
        a.r[0] = rd32(GLOBAL_G);
        a.r[1] = 0u;
        a.r[2] = 0u;
        (void)tc_call(0x8c04c1beu, &a);
        wr32(GLOBAL_G, 0u);
        /* LAB_8c098f52 */
        return 0xffffffffu;
    }

    /* LAB_8c098f0e: call 0x8c08ed9a(rd32(q), 0, x) */
    a.r[0] = rd32(q);
    a.r[1] = 0u;
    a.r[2] = x;
    (void)tc_call(0x8c08ed9au, &a);

    q = rd32(GLOBAL_G);
    wr32(q + 4u, rd32(q) + rd32(FRAME_F + 4u));
    q = rd32(GLOBAL_G);
    wr32(q + 8u, rd32(q + 4u) + rd32(FRAME_F));
    q = rd32(GLOBAL_G);
    wr32(q + 0xcu, p2);
    q = rd32(GLOBAL_G);
    wr32(q + 0x10u, p1);
    q = rd32(GLOBAL_G);
    wr32(q + 0x14u, p3);
    /* LAB_8c098f3c */
    return 0u;
}
