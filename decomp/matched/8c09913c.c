#include "tc_rt.h"

u32 fn_8c09913c(s32 param_1, s32 param_2, s32 param_3, s32 param_4)
{
    TcArgs ta = {0};
    u32 r13;
    u32 r12 = 0;
    u32 r11 = 0;
    u32 r10;
    u32 r5 = 0;
    u32 r4 = 0;
    u32 r2;
    u32 r0;
    u32 g;
    u32 g2;
    u32 cnt;
    u32 p2;
    u32 p3;
    u32 p4;

    r13 = (u32)param_1;
    p2 = (u32)param_2;
    p3 = (u32)param_3;
    p4 = (u32)param_4;
    r10 = p3;
    wr32(0x8cffdfdc, p2);

    g = rd32(0x8c0b023c);
    if (g == 0) goto L_call0;
    if (rd32(g + 4) == 0) goto L_call0;
    r12 = rd32(g + 4);
    cnt = rd32(g + 0xc);
    r5 = 0;
    if (!((s32)cnt > 0)) goto L_182;
L_172:
    if (rd32(r12) == 0) goto L_182;
    cnt = rd32(g + 0xc);
    r5 = r5 + 1;
    r12 = r12 + 0x18;
    if ((s32)r5 < (s32)cnt) goto L_172;
L_182:
    if (rd32(g + 0xc) != r5) goto L_1ac;
    return 0;

L_call0:
    ta.r[0] = 1;
    ta.r[1] = 0x18;
    ta.r[2] = 0;
    ta.r[3] = p4;
    r12 = tc_call(0x8c04c18c, &ta);
    if (r12 == 0) return 0;
    goto L_1ac;

L_1ac:
    p2 = rd32(0x8cffdfdc);
    if (p2 == 0) goto L_1e2;
    cnt = rd32(r13 + 4);
    r10 = 0;
    if (!((s32)cnt > 0)) goto L_238;
L_1be:
    ta.r[0] = r13 + 0xe4 + 0x70 * r10;
    ta.r[1] = rd32(0x8cffdfdc);
    ta.r[2] = p3;
    ta.r[3] = p4;
    r0 = tc_call(0x8c08eda0, &ta);
    if (r0 != 0) goto L_1d6;
    r11 = r13 + 0xd0 + 0x70 * r10;
    goto L_238;
L_1d6:
    cnt = rd32(r13 + 4);
    r10 = r10 + 1;
    if ((s32)r10 < (s32)cnt) goto L_1be;
    goto L_238;

L_1e2:
    if (p3 == 0xFFFFFFFFu) goto L_1f8;
    if (p4 != 0) goto L_1f8;
    r11 = r13 + 0xd0 + 0x70 * (p3 - 1);
    goto L_238;
L_1f8:
    if (p4 == 0) goto L_238;
    r5 = 0;
    if ((s32)p3 >= 1) goto L_206;
    r10 = 1;
L_206:
    cnt = rd32(r13 + 4);
    r4 = 0;
    if (!((s32)cnt > 0)) goto L_238;
L_20e:
    r2 = rd32(r13 + 0xd0 + 0x70 * r4);
    if (r2 != p4) goto L_230;
    r5 = r5 + 1;
    if (r5 != r10) goto L_230;
    r11 = r13 + 0xd0 + 0x70 * r4;
    goto L_238;
L_230:
    cnt = rd32(r13 + 4);
    r4 = r4 + 1;
    if ((s32)r4 < (s32)cnt) goto L_20e;

L_238:
    if (r11 != 0) goto L_254;
    g2 = rd32(0x8c0b023c);
    if (g2 == 0) goto L_24a;
    if (rd32(g2 + 4) != 0) return 0;
L_24a:
    ta.r[0] = r12;
    (void)tc_call(0x8c04c1be, &ta);
    return 0;

L_254:
    wr32(r12 + 4, r11);
    r2 = rd32(r11);
    wr32(r12, r2);
    r2 = rd32(r11 + 0x5c);
    wr32(r12 + 8, r2);
    ta.r[0] = r12;
    (void)tc_call(0x8c0990da, &ta);
    wr32(r11 + 0x5c, r12);
    wr32(r11 + 0x60, 1);
    return r12;
}
