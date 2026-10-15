#include "tc_rt.h"

static u32 call1(u32 target, u32 r4)
{
    TcArgs args = {0};
    args.r[0] = r4;
    return tc_call(target, &args);
}

static u32 call2(u32 target, u32 r4, u32 r5)
{
    TcArgs args = {0};
    args.r[0] = r4;
    args.r[1] = r5;
    return tc_call(target, &args);
}

static u32 call3(u32 target, u32 r4, u32 r5, u32 r6)
{
    TcArgs args = {0};
    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    return tc_call(target, &args);
}

static u32 call4(u32 target, u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs args = {0};
    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    return tc_call(target, &args);
}

u32 fn_8c04afe0(u32 param_1)
{
    /* r15 at entry is 0x8cffe000; 7 pushes (28 bytes) and sub #12 give 0x8cffdfd8 */
    u32 sp = 0x8cffdfd8u;
    u32 piVar4;
    u32 piVar5;
    u32 piVar7;
    u32 piStack24;
    u32 iVar6;
    u32 iVar8;
    u32 r3;
    u32 r0v;

    wr32(sp, param_1);
    piVar4 = call1(0x8c04f0cc, 12u);
    if (piVar4 == 0) {
        return 0;
    }
    piVar5 = call1(0x8c04ead0, param_1);
    if (piVar5 == 0) {
        call1(0x8c04f102, piVar4);
        return 0;
    }
    iVar8 = rd32(piVar5 + 4);
    if (rd32(piVar5) != 0x20494850u || iVar8 == 0 || rd32(piVar5 + 8) != 5u) {
        goto lab_092;
    }
    iVar6 = call1(0x8c04f0cc, rd32(piVar5 + 12) * 140u);
    if (iVar6 == 0) {
        goto lab_092;
    }
    call3(0x8c04efa8, iVar6, piVar5 + 24, rd32(piVar5 + 12) * 140u);
    piVar7 = iVar8 + piVar5 + 8;
    if (rd32(piVar7) != 0x45564157u) {
        goto lab_08e;
    }
    piStack24 = piVar7 + 8;
    r3 = rd32(piVar7 + 4);
    wr32(sp, r3);
    wr32(sp + 4, piStack24);
    r0v = call2(0x8c04f748, piStack24, r3);
    wr32(sp + 8, r0v);
    call2(0x8c04eed8, piVar4, 12u);
    wr32(piVar4, rd32(piVar5 + 12));
    wr32(piVar4 + 8, iVar6);
    if (call4(0x8c04aefa, piVar4, 0x8c04a9c4u, sp + 4, 0x8c04a9feu) != 0) {
        return piVar4;
    }

lab_08e:
    call1(0x8c04f102, iVar6);

lab_092:
    call1(0x8c04f102, piVar5);
    call1(0x8c04f102, piVar4);
    return 0;
}
