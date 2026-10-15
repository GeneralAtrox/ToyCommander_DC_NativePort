#include "game.h"

/* Runs the first step and stops on a negative result. Then, if the world's flag 0x8 is set or param_2 is nonzero,
 * runs the hook at 0x28, the 0x8c06e032 step with the 0xc value, bumps the counter at 0xac and runs the hook at
 * 0x2c. Otherwise it runs the 0x8c06e032 step with 0 and bumps the counter at 0x90. */
s32 fn_8c09774c(s32 param_1, s32 param_2)
{
    GameWorld *world = (GameWorld *)(uintptr_t)(u32)param_1;
    u8 *bytes = (u8 *)world;
    u32 (*hook)(s32, s32);
    u32 arg_84;
    u32 arg_c;
    u32 status;
    u32 run;
    u32 step;

    arg_84 = *(u32 *)(bytes + 0x84);
    status = fn_8c06ddc0((s32)WORLD_WORD_10(world), (s32)arg_84);
    if ((s32)status < 0) {
        return -1988;
    }

    run = (u32)param_2;
    if ((*(u8 *)(bytes + 0xbb) & 0x8u) != 0u) {
        run = 1u;
    }

    if (run == 0u) {
        fn_8c06e032((s32)WORLD_WORD_10(world), 0);
        *(u32 *)(bytes + 0x90) += 1u;
        return 0;
    }

    hook = (u32 (*)(s32, s32))(uintptr_t)*(u32 *)(bytes + 0x28);
    status = hook(param_1, (s32)arg_84);
    if (status != 0u) {
        return (s32)status;
    }

    arg_c = *(u32 *)(bytes + 0xc);
    step = fn_8c06e032((s32)WORLD_WORD_10(world), (s32)arg_c);
    *(u32 *)(bytes + 0xac) += 1u;

    hook = (u32 (*)(s32, s32))(uintptr_t)*(u32 *)(bytes + 0x2c);
    (void)hook(param_1, (s32)arg_c);

    if (step == 0xfffffffau) {
        return -1991;
    }
    return 0;
}
