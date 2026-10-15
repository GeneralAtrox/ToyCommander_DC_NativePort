#include "tc_rt.h"

/* Callee stack-argument words: @(0,r15)..@(28,r15) at the call. */
static void tc_stack_words(TcArgs *a, u32 frame)
{
    u32 k;

    for (k = 0; k < 8; k++) {
        a->s[k] = rd32(frame + 4 * k);
    }
}

u32 fn_8c05e932(s32 param_2, u32 param_3, u32 param_4)
{
    /* r15 is 0x8cffe000 at entry; the frame starts 0x40 below it. */
    u32 frame = 0x8cffdfc0u;
    u32 iVar2;
    u32 iVar3;
    u32 ret;
    f32 fr2;
    f32 fr3;

    wr32(frame + 0x4, (u32)param_2);
    wr32(frame, param_3);
    iVar2 = rd32(param_3);
    iVar3 = rd32(param_4);

    {
        TcArgs a = {0};
        a.r[0] = frame + 0x20;
        a.r[1] = iVar2 + 0x4;
        a.r[2] = param_3 + 0x4;
        tc_stack_words(&a, frame);
        (void)tc_call(0x8c05d566u, &a);
    }

    {
        TcArgs a = {0};
        a.r[0] = frame + 0x14;
        a.r[1] = iVar3 + 0x4;
        a.r[2] = param_4 + 0x4;
        tc_stack_words(&a, frame);
        (void)tc_call(0x8c05d566u, &a);
    }

    {
        TcArgs a = {0};
        a.r[0] = frame + 0x20;
        a.r[1] = frame + 0x14;
        a.fr[0] = rdf32(iVar2 + 0x10);
        a.fr[1] = rdf32(iVar3 + 0x10);
        tc_stack_words(&a, frame);
        ret = tc_call(0x8c07eadc, &a);
    }

    if (ret == 0) {
        return 0;
    }

    {
        TcArgs a = {0};
        a.r[0] = frame + 0x14;
        a.r[1] = iVar3 + 0x14;
        a.r[2] = param_4 + 0x4;
        tc_stack_words(&a, frame);
        (void)tc_call(0x8c05d566u, &a);
    }

    {
        TcArgs a = {0};
        a.r[0] = frame + 0x8;
        a.r[1] = iVar3 + 0x20;
        a.r[2] = param_4 + 0x4;
        tc_stack_words(&a, frame);
        (void)tc_call(0x8c05d566u, &a);
    }

    wr32(frame, iVar3 + 0x2c);

    {
        TcArgs a = {0};
        a.r[0] = (u32)param_2;
        a.r[1] = frame + 0x20;
        a.r[2] = frame + 0x14;
        a.r[3] = frame + 0x8;
        a.fr[2] = rdf32(iVar3 + 0x30);
        a.fr[0] = rdf32(iVar2 + 0x10);
        a.fr[1] = rdf32(iVar3 + 0x2c);
        tc_stack_words(&a, frame);
        (void)tc_call(0x8c07e4beu, &a);
    }

    /* 0xb8d1b717 is loaded into FPUL as raw bits and copied to fr3 by fsts. */
    fr3 = -13743895.0f / 137438953472.0f;
    fr2 = rdf32((u32)param_2 + 0x18);

    return (fr3 > fr2) ? 1u : 0u;
}
