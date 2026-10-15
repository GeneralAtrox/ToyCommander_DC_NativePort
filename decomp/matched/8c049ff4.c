#include "tc_rt.h"

/* jsr/bsr helper: r4..r7 as the original sets them, no FPU or stack arguments. */
static u32 call_regs(u32 target, u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs a = { { r4, r5, r6, r7 }, { 0 }, { 0 }, { 0 } };
    return tc_call(target, &a);
}

u32 fn_8c049ff4(u32 param_1, u32 param_2, u32 param_3, s32 param_4, u32 param_r4)
{
    u32 r0;
    u32 r4;
    u32 r5;
    u32 r6;

    /* mov.l r6,@r15 : the local at r15 (0x8cffe000 - 16) holds param_2 */
    wr32(0x8cffdff0u, param_2);
    r6 = rd32(0x8c0a7588u);
    r5 = rd32(0x8c0a758cu);

    if (param_4 == 0) {
        r0 = call_regs(0x8c04cf18u, param_r4, 0, r6, param_3);
        wr32(param_1, r0);
        return r0;
    }

    if (param_4 == 2) {
        r4 = rd32(param_1);
        if (r6 != 0) {
            call_regs(0x8c04e50eu, r4, r5, r6, param_3);
            wr32(0x8c0a7588u, 0);
        } else if (r4 != 0) {
            if (r5 != 0) {
                call_regs(0x8c04d9deu, r4, r5, r6, param_3);
            } else {
                call_regs(0x8c04f854u, r4, r5, r6, param_3);
            }
        }
        return 1;
    }

    if (param_4 == 1) {
        r4 = rd32(param_1);
        r6 = rd32(param_3);
        return call_regs(0x8c04cfacu, r4, param_2, r6, param_3);
    }

    if (param_4 == 4) {
        r0 = call_regs(0x8c04ec28u, param_r4, param_2, r6, param_3);
        return r0 != 0 ? 1u : 0u;
    }

    if (param_4 == 3) {
        r0 = call_regs(0x8c04d07au, param_r4, r5, r6, param_3);
        wr32(param_3, r0);
        return r0 != 0 ? 1u : 0u;
    }

    if (param_4 == 5) {
        r4 = rd32(param_1);
        if (r6 != 0) {
            r0 = call_regs(0x8c04e520u, r4, 0, 0, param_3);
        } else if (r5 == 0) {
            r0 = call_regs(0x8c04f89cu, r4, 0, 0, param_3);
        } else {
            r0 = call_regs(0x8c04db8cu, r4, 0, 0, param_3);
        }
        return r0;
    }

    return 0;
}
