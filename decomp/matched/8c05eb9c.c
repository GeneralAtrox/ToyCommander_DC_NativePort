#include "tc_rt.h"

/* Calls a callee that takes its arguments in r4..r6. */
static u32 call_r3(u32 target, u32 r4, u32 r5, u32 r6)
{
    TcArgs a;

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = 0u;
    return tc_call(target, &a);
}

/* Calls a callee that takes its arguments in r4..r5. */
static u32 call_r2(u32 target, u32 r4, u32 r5)
{
    TcArgs a;

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = 0u;
    a.r[3] = 0u;
    return tc_call(target, &a);
}

u32 fn_8c05eb9c(s32 param_1, u32 param_2, u32 param_3)
{
    /* sp is the frame base the original sets up with add #-0x80,r15. */
    u32 sp;
    u32 iVar3;
    u32 iVar4;
    u32 ret;
    u32 p;
    f32 f4;
    f32 f5;
    TcArgs a;

    sp = 0x8cffdf64u;
    wr32(sp, (u32)param_1);

    iVar3 = rd32(param_3);
    iVar4 = rd32(param_2);

    call_r3(0x8c05d566u, sp + 0x14u, iVar4 + 4u, param_2 + 4u);
    call_r3(0x8c05d566u, sp + 0x08u, iVar3 + 4u, param_3 + 4u);

    f4 = rdf32(iVar4 + 0x10u);
    f5 = rdf32(iVar3 + 0x10u);
    a.r[0] = sp + 0x14u;
    a.r[1] = sp + 0x08u;
    a.r[2] = 0u;
    a.r[3] = 0u;
    a.fr[0] = f4;
    a.fr[1] = f5;
    ret = tc_call(0x8c07eadcu, &a);
    if (ret == 0u) {
        return 0u;
    }

    call_r3(0x8c05d566u, sp + 0x14u, iVar4 + 0x14u, param_2 + 4u);
    call_r3(0x8c05d566u, sp + 0x08u, iVar4 + 0x20u, param_2 + 4u);
    call_r3(0x8c05d7b8u, sp + 0x20u, iVar3 + 0x14u, param_3 + 4u);

    /* Stack argument (5th) and the spill slot the original stores before the call. */
    wr32(sp - 4u, sp + 0x08u);
    wr32(sp + 4u, iVar4 + 0x2cu);
    f5 = rdf32(iVar4 + 0x30u);
    f4 = rdf32(iVar4 + 0x2cu);
    a.r[0] = rd32(sp);
    a.r[1] = sp + 0x20u;
    a.r[2] = iVar3 + 0x74u;
    a.r[3] = sp + 0x14u;
    a.fr[0] = f4;
    a.fr[1] = f5;
    /* Stack words at @(0,r15)..@(28,r15); r15 is sp-4 at this call. */
    a.s[0] = rd32(sp - 4u);
    a.s[1] = rd32(sp);
    a.s[2] = rd32(sp + 4u);
    a.s[3] = rd32(sp + 8u);
    a.s[4] = rd32(sp + 12u);
    a.s[5] = rd32(sp + 16u);
    a.s[6] = rd32(sp + 20u);
    a.s[7] = rd32(sp + 24u);
    ret = tc_call(0x8c080098u, &a);
    if (ret == 0u) {
        return 0u;
    }

    p = rd32(sp);
    call_r2(0x8c05d532u, p + 0x0cu, p + 0x0cu);
    return 1u;
}
