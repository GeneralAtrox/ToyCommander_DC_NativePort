#include "game.h"

/* Control: passes the pitch local where the yaw goes and the yaw local where the pitch goes. */
void fn_8c035af0(s32 param_2, u32 param_3, u32 param_4, s32 param_5)
{
    u8 *entity = (u8 *)(uintptr_t)(u32)param_2;
    f32 *to = (f32 *)(uintptr_t)param_3;
    u8 *unit = *(u8 **)(entity + 0x10c);
    u32 kind = **(u32 **)(entity + 0x100);
    s32 pitch = 0;
    s32 yaw = 0;

    if ((kind & 0xau) != 0u && *(u32 *)(unit + 0x144) == 0u && 0.0f > *(f32 *)(unit + 0x168)) {
        to[0] = -to[0];
        to[1] = -to[1];
        to[2] = -to[2];
    }
    CamAngles_Delta(param_5 != 0 ? &yaw : NULL, &pitch, to, (const f32 *)(unit + 0xd8),
                    (const f32 *)(uintptr_t)param_4);
    *(f32 *)(unit + 0x15c) = Math_ClampUnit((f32)yaw * (1.0f / 4096.0f));
    if (param_5 != 0) {
        *(f32 *)(unit + 0x160) = Math_ClampUnit((f32)pitch * (1.0f / 4096.0f));
    }
}
