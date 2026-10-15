#include "tc_rt.h"

void fn_8c04b56a(u32 param_r4, f32 param_fr4)
{
    TcArgs a = {0};
    u32 fp = 0x8cffdfc4u;
    u32 r13 = param_r4;
    u32 r4 = 0;
    u32 r10 = 0;
    u32 r11 = 0;
    u32 r12 = 0;
    u32 r3 = 0;
    u32 slot = 0;
    u32 t = 0;
    f32 fr0 = 0.0f;
    f32 fr2 = 0.0f;
    f32 fr3 = 0.0f;

    wrf32(fp + 0xc, param_fr4);
    wr32(fp + 0x18, 1);
    wr32(fp + 0x1c, 1);
    r3 = rd32(r13);
    r4 = 0;
    if (r3 == 0) {
        r4 = 1;
        wr32(r13, rd32(0x8c0a76c4u));
    }
    wr32(fp + 0x10, (r4 == 0) ? 1u : 0u);
    r10 = 0;
    goto L706;

L5e4:
    slot = r13 + 0x7cu + (r10 << 2);
    r3 = rd32(r13 + 0x78);
    r11 = r3 + r10 * 140u;
    r12 = rd32(slot);
    if (r12 != 0xffffffffu) goto L622;
    if (rd32(fp + 0x10) == 0) goto L616;
    if (rd16(r13 + 0xa) != 0) goto L616;
    if (rd8(r11 + 2) != 0) goto L704;

L616:
    if (r12 != 0xffffffffu) goto L622;
    a.r[0] = r11;
    tc_call(0x8c04aed2u, &a);

L622:
    a.r[0] = r11;
    a.r[1] = fp;
    a.r[2] = fp + 4u;
    a.fr[0] = rdf32(r13 + 0xc);
    tc_call(0x8c04b328u, &a);
    fr2 = rdf32(fp);
    fr3 = rdf32(fp + 0xc);
    fr2 = fr2 * fr3;
    wrf32(fp, fr2);
    if (1.0f > fr2) goto L6ec;
    if (rd32(fp + 0x10) == 0) goto L654;
    a.r[0] = r11;
    a.r[1] = r13;
    a.r[2] = 0;
    fr0 = tc_callf(0x8c04b3f4u, &a);
    fr3 = rdf32(fp);
    fr3 = fr3 * fr0;
    wrf32(fp, fr3);

L654:
    fr2 = rdf32(fp);
    fr3 = 1.0f;
    if (fr3 > fr2) goto L6ec;
    if (rd32(fp + 0x1c) == 0) goto L672;
    a.r[0] = r13;
    a.r[1] = 0;
    t = tc_call(0x8c04b438u, &a);
    wr32(fp + 8, t);
    wr32(fp + 0x1c, 0);

L672:
    if (rd32(fp + 0x18) == 0) goto L682;
    a.r[0] = r13;
    fr0 = tc_callf(0x8c04b4acu, &a);
    wrf32(fp + 0x14, fr0);
    wr32(fp + 0x18, 0);

L682:
    fr3 = rdf32(fp + 0x14);
    fr2 = rdf32(fp + 4);
    fr2 = fr2 + fr3;
    wrf32(fp + 4, fr2);
    if (r12 != 0xffffffffu) goto L6b8;
    fr3 = rdf32(fp);
    a.r[0] = rd32(r11 + 4);
    a.r[1] = (u32)sh4_ftrc(fr3);
    a.r[2] = rd32(fp + 8);
    a.r[3] = rd8(r11 + 2);
    a.fr[0] = rdf32(fp + 4);
    wr32(slot, tc_call(0x8c04ac6au, &a));
    goto L704;

L6b8:
    a.fr[0] = fr2;
    a.r[0] = r12;
    tc_callf(0x8c04ad6cu, &a);
    fr3 = rdf32(fp);
    a.r[0] = r12;
    a.r[1] = (u32)sh4_ftrc(fr3);
    tc_call(0x8c04ad94u, &a);
    a.r[0] = r12;
    a.r[1] = rd32(fp + 8);
    tc_call(0x8c04adcau, &a);
    goto L704;

L6ec:
    if (r12 == 0xffffffffu) goto L704;
    a.r[0] = r12;
    tc_call(0x8c04ad22u, &a);
    wr32(slot, 0xffffffffu);

L704:
    r10 = r10 + 1;

L706:
    r3 = rd32(r13 + 0x74);
    if ((s32)r10 < (s32)r3) goto L5e4;
}
