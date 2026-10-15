#include "tc_rt.h"

void fn_8c04bcd0(s32 param_r4, u32 param_r5, s32 param_r6)
{
    TcArgs a = {0};
    u32 sp = 0x8cffe000u - 0x2cu; /* r15 at entry, minus the 7 saves and add #-0x10 */
    u32 p = (u32)param_r4;
    u32 fn;
    u32 r0;
    u32 k;
    u32 r9;
    u32 r10;
    u32 r11;
    s32 r12;

    wr32(sp + 0x8u, param_r5);
    wr32(sp + 0x4u, (u32)param_r6);
    wrf32(sp, 1.0f);

    a.r[0] = p;
    r0 = tc_call(0x8c04bb78u, &a);
    if (r0 == 0u) {
        return;
    }

    fn = rd32(p + 0x70u);
    wr32(sp + 0xcu, fn);
    if (fn != 0u) {
        wr32(sp - 0x4u, sp);
        wr32(sp - 0x8u, rd16(p + 0xau));
        wr32(sp - 0xcu, p + 0x10u);
        a.r[0] = rd32(p + 0x6cu);
        a.r[1] = p + 0x30u;
        a.r[2] = p + 0x24u;
        a.r[3] = p + 0xcu;
        for (k = 0u; k < 8u; k++) {
            a.s[k] = rd32(sp - 0xcu + 4u * k);
        }
        r0 = tc_call(fn, &a);
        if (r0 == 0u) {
            a.r[0] = p;
            tc_call(0x8c04b17au, &a);
            return;
        }
    }

    if (rd32(p + 0x10u) != 0u) {
        r10 = p + 0x3cu;
        r9 = p + 0x14u;
        r12 = (s32)rd32(sp + 0x4u);
        r11 = rd32(sp + 0x8u);
        if (r12 > 0) {
            do {
                a.r[0] = rd32(r11);
                r11 += 4u;
                tc_call(0x8c0614c0u, &a);
                a.r[0] = p + 0x30u;
                tc_call(0x8c063588u, &a);
                tc_call(0x8c061bb4u, &a);
                a.r[0] = r10;
                tc_call(0x8c0635b8u, &a);
                r12 -= 1;
                wrf32(r9, tc_callf(0x8c0636c2u, &a));
                r10 += 12u;
                r9 += 4u;
            } while (r12 > 0);
        }
    }

    a.r[0] = p;
    a.r[1] = rd32(sp + 0x4u);
    a.fr[0] = rdf32(sp);
    tc_call(0x8c04b724u, &a);
}
