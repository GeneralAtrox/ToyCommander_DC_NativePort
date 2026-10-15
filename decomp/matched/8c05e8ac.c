#include "tc_rt.h"

u32 fn_8c05e8ac(s32 param_1, u32 param_2, u32 param_3)
{
    /* r15 at entry is 0x8cffe000; the original's frame is 0x20 bytes below the 4 pushed registers */
    u32 sp = 0x8cffe000u - 0x30u;
    u32 p1 = (u32)param_1;
    u32 r11;
    u32 r13;
    f32 fr2;
    f32 fr3;
    TcArgs a = {0};

    wr32(sp + 0x4, param_2);
    wr32(sp + 0x0, param_3);

    r11 = rd32(param_2) + 0x4;
    r13 = rd32(param_3) + 0x4;

    /* fn_8c05d566(sp+0x14, *p2+4, p2+4) */
    a.r[0] = sp + 0x14;
    a.r[1] = r11;
    a.r[2] = param_2 + 0x4;
    (void)tc_call(0x8c05d566u, &a);

    /* fn_8c05d566(sp+0x8, *p3+4, p3+4) */
    a.r[0] = sp + 0x8;
    a.r[1] = r13;
    a.r[2] = param_3 + 0x4;
    (void)tc_call(0x8c05d566u, &a);

    /* fn_8c07eadc(sp+0x14, sp+0x8, fr4 = *(r11+12), fr5 = *(r13+12)) */
    a.r[0] = sp + 0x14;
    a.r[1] = sp + 0x8;
    a.fr[0] = rdf32(r11 + 0xc);
    a.fr[1] = rdf32(r13 + 0xc);
    if (tc_call(0x8c07eadcu, &a) == 0) {
        return 0;
    }

    /* fn_8c07ea08(p1, sp+0x14, sp+0x8, fr4 = *(r11+12), fr5 = *(r13+12)) */
    a.r[0] = p1;
    a.r[1] = sp + 0x14;
    a.r[2] = sp + 0x8;
    a.fr[0] = rdf32(r11 + 0xc);
    a.fr[1] = rdf32(r13 + 0xc);
    (void)tc_call(0x8c07ea08u, &a);

    /* fcmp/gt fr2,fr3: T = (fr3 > fr2), fr3 = constant at 0x8c05eb84, fr2 = *(p1+0x18) */
    fr3 = rdf32(0x8c05eb84u);
    fr2 = rdf32(p1 + 0x18);
    if (fr3 > fr2) {
        return 0;
    }

    fr3 = rdf32(p1 + 0x18);
    wrf32(p1 + 0x18, -fr3);
    return 1;
}
