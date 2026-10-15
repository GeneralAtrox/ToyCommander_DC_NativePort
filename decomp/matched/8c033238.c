#include "tc_rt.h"

/* One call with r4..r7 filled in as the original sets them before the jsr/bsr. */
static u32 call_r(u32 target, u32 a4, u32 a5, u32 a6, u32 a7)
{
    TcArgs args = {0};

    args.r[0] = a4;
    args.r[1] = a5;
    args.r[2] = a6;
    args.r[3] = a7;
    return tc_call(target, &args);
}

u32 fn_8c033238(void)
{
    /* r15 after the prologue: entry 0x8cffe000 minus the 0x1c register saves and the 0x14 locals. */
    u32 sp = 0x8cffdfd0u;
    u32 r0, r2, r3, r4, r5, r6;

    /* 0x8c033250 */
    r0 = rd32(0x8c0a72acu);
    r5 = r0;
    if (r0 != 0xffffffffu) {
        goto L_3329a;
    }

    /* LAB_8c03325a */
    r4 = 0x8c0a5a6cu;
    r2 = rd32(r4) | 0x01000000u;
    wr32(r4, r2);
    r5 = 0xfeffffffu;
    r0 = rd32(0x8c0a6194u);
    if (r0 == 0xfffffffeu) {
        goto L_3276;
    }
    if (r0 == 0) {
        goto L_328a;
    }
    return 0;

L_3276:
    /* 0x8c033276 */
    wr32(0x8c0a72a8u, 0xffffffffu);
    wr32(0x8c0a7298u, 0xffffffffu);
    r3 = rd32(r4) & r5;
    wr32(r4, r3);
    wr32(0x8c0a72acu, 0u);
    return 0xffffffffu;

L_328a:
    /* 0x8c03328a */
    wr32(0x8c0a72b4u, 0xffffffffu);
    wr32(0x8c0a72acu, 0u);
    r2 = rd32(r4) & r5;
    wr32(r4, r2);
    return 0;

L_3329a:
    /* 0x8c03329a */
    r4 = rd32(0x8c0a72b4u);
    if ((s32)r4 >= 0) {
        goto L_332cc;
    }

    /* LAB_8c0332a0 */
    r4 = rd32(0x8c0a7298u);
    r5 = 0x8c09faccu;
    r6 = sp;
    r0 = call_r(0x8c0b0fe6u, r4, r5, r6, 0x8c0a72b0u);
    if (r0 != 0) {
        wr32(0x8c0a72acu, 0xffffffffu);
        return 0;
    }

    /* LAB_8c0332b4 */
    r4 = 0x8c0d5418u;
    r6 = 8;
    r5 = sp + 0xau;
    r0 = call_r(0x8c068190u, r4, r5, r6, 0x8c0a72b0u);
    if (r0 != 0) {
        wr32(0x8c0a72acu, 0xffffffffu);
        return 0;
    }
    wr32(0x8c0a72b4u, 0u);
    return 0;

L_332cc:
    /* 0x8c0332cc */
    r0 = rd32(0x8c0a72b0u);
    r6 = 2;
    if (r0 == 1) {
        goto L_332f4;
    }
    if (r0 == 2) {
        goto L_33a0;
    }
    if (r0 == 3) {
        goto L_33cc;
    }
    if (r0 == 4) {
        goto L_33f2;
    }
    if (r0 == 5) {
        goto L_347a;
    }
    return 0;

L_332f4:
    /* 0x8c0332f4 */
    if (r4 != 0) {
        goto L_3360;
    }

    /* LAB_8c0332f8 */
    wr32(0x8c0a72b4u, 1u);
    r4 = rd32(0x8c0a7298u);
    r5 = 0x8c09faccu;
    r0 = call_r(0x8c067988u, r4, r5, r6, 0x8c0a72b0u);
    r6 = r0;
    if (r6 == 0) {
        goto L_331a;
    }
    r0 = call_r(0x8c032ab6u, r4, r5, r6, 0x8c0a72b0u);
    if (r0 != 0) {
        goto L_3316;
    }
    goto L_3410;

L_3316:
    /* 0x8c033316 */
    wr32(0x8c0a72acu, 1u);
    return 0;

L_331a:
    /* 0x8c03331a */
    (void)call_r(0x8c032a54u, r4, r5, r6, 0x8c0a72b0u);
    return 0;

L_3360:
    /* 0x8c033360 */
    if (r5 != 1) {
        return 0;
    }
    /* LAB_8c03336c */
    if ((s32)r4 < (s32)r6) {
        goto L_338e;
    }
    goto L_BIG;

L_338e:
    /* 0x8c03338e */
    r3 = rd32(0x8c0a72b4u) + 1;
    wr32(0x8c0a72b4u, r3);
    wr32(0x8c0a72acu, 0u);
    r0 = call_r(0x8c033026u, r4, r5, r6, 0x8c0a72b0u);
    if (r0 == 0) {
        goto L_3410;
    }
    wr32(0x8c0a72acu, 1u);
    return 0;

L_3410:
    /* 0x8c033410 */
    wr32(0x8c0a72acu, 0xffffffffu);
    return 0;

L_33a0:
    /* 0x8c0333a0 */
    if (r4 != 0) {
        goto L_33ac;
    }
    /* LAB_8c0333a4 */
    wr32(0x8c0a72b4u, 1u);
    (void)call_r(0x8c032a54u, r4, r5, r6, 0x8c0a72b0u);
    return 0;

L_33ac:
    /* 0x8c0333ac */
    if (r5 != 1) {
        return 0;
    }
    /* LAB_8c0333b8 */
    r5 = 0x8c0d4d18u;
    r4 = 0x8c0d45a0u;
    r6 = 0x580u;
    wr32(0x8c0a72b4u, 0xffffffffu);
    wr32(0x8c0a72acu, 0u);
    (void)call_r(0x8c04efa8u, r4, r5, r6, 0x8c0a72b0u);
    (void)call_r(0x8c0327d8u, r4, r5, r6, 0x8c0a72b0u);
    return 1;

L_33cc:
    /* 0x8c0333cc */
    if (r4 != 0) {
        goto L_33da;
    }
    /* LAB_8c0333d0 */
    wr32(0x8c0a72b4u, 1u);
    (void)call_r(0x8c032fa4u, 0u, r5, r6, 0x8c0a72b0u);
    return 0;

L_33da:
    /* 0x8c0333da */
    if (r5 != 1) {
        return 0;
    }
    /* LAB_8c0333e2 */
    r5 = 0x8c0d5298u;
    r4 = 0x8c0d4b20u;
    r6 = 0x180u;
    wr32(0x8c0a72b4u, 0xffffffffu);
    wr32(0x8c0a72acu, 0u);
    (void)call_r(0x8c04efa8u, r4, r5, r6, 0x8c0a72b0u);
    return 1;

L_33f2:
    /* 0x8c0333f2 */
    if (r4 != 0) {
        goto L_3440;
    }
    /* LAB_8c0333f6: same code as LAB_8c0332f8 */
    wr32(0x8c0a72b4u, 1u);
    r4 = rd32(0x8c0a7298u);
    r5 = 0x8c09faccu;
    r0 = call_r(0x8c067988u, r4, r5, r6, 0x8c0a72b0u);
    r6 = r0;
    if (r6 == 0) {
        goto L_3418;
    }
    r0 = call_r(0x8c032ab6u, r4, r5, r6, 0x8c0a72b0u);
    if (r0 != 0) {
        goto L_3316;
    }
    goto L_3410;

L_3418:
    /* 0x8c033418 */
    (void)call_r(0x8c032a54u, r4, r5, r6, 0x8c0a72b0u);
    return 0;

L_3440:
    /* 0x8c033440 */
    if (r5 != 1) {
        return 0;
    }
    /* LAB_8c033448 */
    if ((s32)r4 < (s32)r6) {
        goto L_346a;
    }
    goto L_BIG;

L_346a:
    /* 0x8c03346a */
    r2 = rd32(0x8c0a72b4u) + 1;
    wr32(0x8c0a72b4u, r2);
    wr32(0x8c0a72acu, 0u);
    (void)call_r(0x8c032fa4u, 1u, r5, r6, 0x8c0a72b0u);
    return 0;

L_347a:
    /* 0x8c03347a */
    if (r4 != 0) {
        goto L_3486;
    }
    /* LAB_8c03347e */
    wr32(0x8c0a72b4u, 1u);
    (void)call_r(0x8c032a54u, r4, r5, r6, 0x8c0a72b0u);
    return 0;

L_3486:
    /* 0x8c033486 */
    if (r5 != 1) {
        return 0;
    }
    /* LAB_8c03348e */
    if ((s32)r4 < (s32)r6) {
        goto L_34b0;
    }
    goto L_BIG;

L_34b0:
    /* 0x8c0334b0 */
    r2 = rd32(0x8c0a72b4u) + 1;
    wr32(0x8c0a72b4u, r2);
    wr32(0x8c0a72acu, 0u);
    (void)call_r(0x8c032fa4u, 0u, r5, r6, 0x8c0a72b0u);
    return 0;

L_BIG:
    /* 0x8c033370, shared by the r4 >= 2 paths of cases 1, 4 and 5 */
    r5 = 0x8c0d4d18u;
    r4 = 0x8c0d45a0u;
    r6 = 0x580u;
    wr32(0x8c0a72b4u, 0xffffffffu);
    wr32(0x8c0a72acu, 0u);
    (void)call_r(0x8c04efa8u, r4, r5, r6, 0x8c0a72b0u);
    r4 = 0x8c0d4b20u;
    r5 = 0x8c0d5298u;
    r6 = 0x180u;
    (void)call_r(0x8c04efa8u, r4, r5, r6, 0x8c0a72b0u);
    (void)call_r(0x8c0327d8u, r4, r5, r6, 0x8c0a72b0u);
    return 1;
}
