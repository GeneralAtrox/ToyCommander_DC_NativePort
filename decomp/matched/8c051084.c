#include "tc_rt.h"

void fn_8c051084(u32 param_r4, s32 param_r5, s32 param_r6, s32 param_r7, f32 param_fr4)
{
    TcArgs args = {0};
    u32 frame = 0x8cffdfe0u;
    u32 count = param_r4;
    u32 i = 0;
    u32 off = 0;

    /* Locals at the new r15: fr4 at @(0,r15), r5 at @(4,r15), r6 at @(8,r15), r7 at @(12,r15). */
    wrf32(frame, param_fr4);
    wr32(frame + 4u, (u32)param_r5);
    wr32(frame + 8u, (u32)param_r6);
    wr32(frame + 12u, (u32)param_r7);

    if (count != 0u) {
        do {
            args.r[0] = (u32)param_r5 + 0x18u + off;
            args.r[1] = (u32)param_r6 + 0x18u + off;
            args.r[2] = (u32)param_r7 + 0x18u + off;
            args.r[3] = (u32)param_r7;
            args.fr[0] = param_fr4;
            (void)tc_callf(0x8c050c48u, &args);
            i = i + 1u;
            off = off + 0x18u;
        } while (i < count);
    }
}
