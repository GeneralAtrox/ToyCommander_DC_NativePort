#include "tc_rt.h"

static u32 call_r(u32 target, u32 a4, u32 a5, u32 a6, u32 a7, u32 s0)
{
    TcArgs a = {{0u, 0u, 0u, 0u},
                {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u},
                {0u, 0u, 0u, 0u}};
    a.r[0] = a4;
    a.r[1] = a5;
    a.r[2] = a6;
    a.r[3] = a7;
    a.s[0] = s0;
    return tc_call(target, &a);
}

s32 fn_8c08d638(u32 param_1, s32 param_2)
{
    u32 P = param_1;
    u32 r0 = 0u;
    u32 r5 = 0u;
    u32 r8 = 2002u;
    u32 r11 = 0u;
    u32 r12 = 0u;
    u32 x = 0u;
    u32 diffv = 0u;
    s32 sr = 0;

    /* mov.l r5,@r15 : r15 = 0x8cffe000 - 36 after the prologue */
    wr32(0x8cffdfdcu, (u32)param_2);

    if (param_2 != 0) {
        if (rd32(P + 452u) == 2002u || rd32(P + 452u) == 2014u) {
            r0 = call_r(0x8c098b7cu, rd32(P + 8u), 0xffffffffu, 0u, 0u, 0u);
            wr32(P + 436u, r0);
            (void)call_r(rd32(P + 0x4cu), P, 0u, 0u, 0u, 0u);
        }
    }

    if (param_2 == 0) goto L_6b8;
    if (param_2 == 512) goto L_778;
    if (param_2 == 1024) goto L_78e;
    if (param_2 == 4) goto L_7a4;
    if (param_2 == 8) goto L_7ba;
    goto L_7d4;

L_6b8:
    r0 = rd32(P + 452u) - 2002u;
    if (r0 >= 14u) goto L_76c;
    if (r0 == 0u) goto L_7d4;
    if (r0 == 1u) goto L_71e;
    if (r0 == 2u || r0 == 3u || r0 == 5u || r0 == 6u || r0 == 7u) goto L_740;
    if (r0 == 9u) goto L_6f4;
    if (r0 == 10u) return (s32)rd32(P + 452u);
    if (r0 == 13u) goto L_702;
    goto L_76c;

L_6f4:
    sr = (s32)call_r(0x8c08d400u, P, 0u, 0u, 0u, 0u);
    if (sr < 0) return sr;
    goto L_702;

L_702:
    (void)call_r(rd32(P + 0x48u), P, 0u, 0u, 0u, 0u);
    wr32(P + 452u, r8);
    wr32(P + 448u, 0u);
    r12 = r8;
    goto L_7d4;

L_71e:
    (void)call_r(rd32(P + 0x50u), P, 0u, 0u, 0u, 0u);
    r0 = call_r(rd32(P + 0x48u), P, 0u, 0u, 0u, 0u);
    if (r0 == 0xfffff841u) goto L_734;
    goto L_766;

L_734:
    wr32(P + 452u, 2003u);
    return 2003;

L_766:
    wr32(P + 452u, r8);
    goto L_7d4;

L_740:
    r0 = call_r(0x8c0974d8u, P, 0u, 0u, 0u, 0u);
    if ((s32)r0 >= 0) goto L_756;
    wr32(P + 452u, 0xfffff842u);
    return -1982;

L_756:
    (void)call_r(rd32(P + 0x50u), P, 0u, 0u, 0u, 0u);
    (void)call_r(rd32(P + 0x48u), P, 0u, 0u, 0u, 0u);
    goto L_766;

L_76c:
    wr32(P + 452u, 0xfffff842u);
    return -1982;

L_778:
    return (s32)call_r(0x8c08d4acu, P, 0u, 0u, 0u, 0u);

L_78e:
    return (s32)call_r(0x8c08d540u, P, 0u, 0u, 0u, 0u);

L_7a4:
    return (s32)call_r(0x8c08d48cu, P, 0u, 0u, 0u, 0u);

L_7ba:
    wr32(P + 452u, 2003u);
    return 2003;

L_7d4:
    r0 = call_r(0x8c09932au, rd32(P), 0u, 0u, 0u, 0u);
    if (r0 == 6u) goto L_7ee;
    r0 = call_r(0x8c09932au, rd32(P), 0u, 0u, 0u, 0u);
    if (r0 != 7u) goto L_810;

L_7ee:
    r0 = call_r(0x8c099316u, rd32(P + 8u), 0u, 0u, 0u, 0u);
    r0 = call_r(0x8c097114u, r0, 0u, 0u, 0u, 0u);
    if (r0 == 0u) goto L_810;
    r0 = call_r(0x8c098a14u, rd32(P), rd32(P + 472u), 0xfffffffeu, 0u, 0u);
    if ((s32)r0 < 0) goto L_856;

L_810:
    r0 = call_r(rd32(P + 0x50u), P, 0u, 0u, 0u, 0u);
    if ((s32)rd32(P + 448u) > (s32)r0) return 0;
    (void)call_r(rd32(P + 0x44u), P, rd32(P + 0x94u), 0u, 0u, 0u);
    r0 = call_r(0x8c09932au, rd32(P), 0u, 0u, 0u, 0u);
    if (r0 == 0u) goto L_846;
    r0 = call_r(0x8c09932au, rd32(P), 0u, 0u, 0u, 0u);
    if (r0 != 5u) goto L_87c;

L_846:
    r0 = call_r(0x8c098a14u, rd32(P), rd32(P + 472u), 0xfffffffeu, 0u, 0u);
    if ((s32)r0 >= 0) goto L_87c;

L_856:
    return -1992;

L_87c:
    if ((s32)rd32(P + 0x74u) >= 0) goto L_8ac;
    wr32(0x8cffdfd8u, 1u);
    r0 = call_r(0x8c08edbcu, rd32(P + 8u), P + 0x84u, P + 0x7cu, 1u, 1u);
    wr32(P + 0x74u, r0);
    if (rd32(P + 0x74u) == 0xffffffffu) goto L_a3a;

L_8ac:
    if ((s32)rd32(P + 0x74u) > -1) goto L_8ba;
    goto L_a68;

L_8ba:
    x = call_r(rd32(P + 0x50u), P, 0u, 0u, 0u, 0u);
    diffv = x - rd32(P + 448u);
    wr32(0x8c1138c4u, diffv);
    if ((rd8(P + 187u) & 8u) != 0u) goto L_966;
    if (rd32(0x8c1138c4u) > (rd32(P + 160u) << 1)) {
        r0 = call_r(0x8c08d588u, P, 0u, 0u, 0u, 0u);
        if (r0 == r8) return (s32)r0;
        return -1981;
    }
    if (rd32(0x8c1138c4u) >= rd32(P + 524u)) goto L_908;
    if ((rd8(P + 184u) & 0x80u) == 0u) goto L_966;

L_908:
    r11 = x;
    if (rd32(0x8c1138c4u) != 0u) goto L_91c;
    wr8(P + 184u, (u8)(rd8(P + 184u) & 0x7fu));
    goto L_966;

L_91c:
    wr8(P + 184u, (u8)(rd8(P + 184u) | 0x80u));

L_926:
    r0 = call_r(0x8c098c40u, rd32(P + 8u), 0u, r11, 0u, 0u);
    if ((s32)r0 < 0) goto L_966;
    if ((r0 & 8u) != 0u) {
        wr32(P + 520u, r11);
        goto L_966;
    }
    r11 = r11 - 1u;
    if ((s32)r11 < 0) goto L_966;
    if ((s32)r11 > (s32)rd32(P + 448u)) goto L_926;

L_966:
    if ((s32)rd32(P + 448u) >= (s32)rd32(P + 520u)) goto L_972;
    goto L_982;

L_972:
    wr32(P + 520u, 0u);
    wr8(P + 184u, (u8)(rd8(P + 184u) & 0xbfu));

L_982:
    if (rd32(P + 520u) != 0u) goto L_9be;
    if (rd32(0x8c1138c4u) >= rd32(P + 524u)) goto L_9a4;
    r5 = ((rd8(P + 184u) & 0x40u) == 0u) ? 1u : 0u;
    r0 = call_r(0x8c09774cu, P, r5, 0u, 0u, 0u);
    r12 = r0;
    goto L_9f4;

L_9a4:
    r0 = call_r(0x8c098c40u, rd32(P + 8u), 0u, rd32(P + 448u), 0u, 0u);
    if ((r0 & 8u) != 0u) goto L_9ce;
    r0 = call_r(0x8c09774cu, P, 0u, 0u, 0u, 0u);
    r12 = r0;
    goto L_9f4;

L_9be:
    r0 = call_r(0x8c098c40u, rd32(P + 8u), 0u, rd32(P + 448u), 0u, 0u);
    if ((r0 & 8u) == 0u) goto L_9e2;

L_9ce:
    r0 = call_r(0x8c09774cu, P, 1u, 0u, 0u, 0u);
    r12 = r0;
    wr8(P + 184u, (u8)(rd8(P + 184u) & 0xbfu));
    goto L_9f4;

L_9e2:
    wr8(P + 184u, (u8)(rd8(P + 184u) | 0x40u));
    wr32(P + 144u, rd32(P + 144u) + 1u);

L_9f4:
    if ((rd8(P + 186u) & 0x10u) == 0u) {
        (void)call_r(0x8c08ef34u, rd32(P), rd32(P + 0x74u), 0u, 0u, 0u);
    }
    if ((s32)r12 < 0) return (s32)r12;
    wr32(P + 0x74u, 0xfffffffdu);
    wr32(P + 448u, rd32(P + 448u) + 1u);
    if ((s32)rd32(P + 440u) > (s32)rd32(P + 436u)) goto L_a28;
    goto L_a68;

L_a28:
    if ((s32)(rd32(P + 440u) - rd32(P + 436u)) >= (s32)rd32(P + 448u)) goto L_a68;

L_a3a:
    return (s32)call_r(0x8c08d588u, P, 0u, 0u, 0u, 0u);

L_a68:
    if (rd32(0x8c1138c4u) < rd32(P + 524u)) goto L_a7e;
    if ((rd8(P + 187u) & 8u) != 0u) goto L_a7e;
    goto L_7d4;

L_a7e:
    return 2002;
}
