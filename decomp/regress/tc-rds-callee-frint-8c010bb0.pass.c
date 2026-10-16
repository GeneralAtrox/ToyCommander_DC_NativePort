#include "game.h"

/* fn_8c0148d8(u32 param_1, u32 param_2, f32 param_fr4) takes param_1 in fr5 (its own harness says so): the call
 * trap passes that u32's bits in fr5, param_2 in r4 and the float in fr4 (RdProto.regs "b4a"). */
u32 fn_8c010bb0(s32 param_1)
{
    u8 *obj = (u8 *)(uintptr_t)(u32)param_1;
    u8 *data;
    s32 limit;

    if ((*(u32 *)(obj + 0x64) & 0x2u) != 0u) {
        return 0;
    }
    data = (u8 *)(uintptr_t)*(u32 *)(obj + 0x10c);
    limit = *(s32 *)(data + 0x220);
    if (*(s32 *)(data + 0x224) >= limit) {
        return 0;
    }
    *(s32 *)(data + 0x224) = limit;
    if (*(s32 *)(data + 0x144) <= 0 || limit <= 0) {
        return 1;
    }
    fn_8c014bd8((u32)(uintptr_t)(data + 0x228), 0, limit, limit);
    if ((*(u32 *)(obj + 0x64) & 0x10000u) != 0u) {
        fn_8c0148d8(0x3f800000u, (u32)(uintptr_t)(data + 0x174), -1.0f);
        *(u32 *)(obj + 0x64) &= 0xfffeffffu;
    }
    return 1;
}
