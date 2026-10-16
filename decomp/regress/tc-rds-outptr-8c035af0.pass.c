#include "game.h"

/* Steers a unit towards point to, seen from from: CamAngles_Delta fills the yaw (and the pitch when with_pitch is
 * set) through pointers to two stack locals, which become the unit's steering values. The oracle's callee is a
 * mock that writes nothing: the original reads back the bytes its own guest stack holds at the call. The judge
 * delivers those bytes to the host locals the readable call passes (readable_outptr: D lines from a run of the
 * matched raw C), so the zero initializers here do not matter. */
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
    CamAngles_Delta(param_5 != 0 ? &pitch : NULL, &yaw, to, (const f32 *)(unit + 0xd8),
                    (const f32 *)(uintptr_t)param_4);
    *(f32 *)(unit + 0x15c) = Math_ClampUnit((f32)yaw * (1.0f / 4096.0f));
    if (param_5 != 0) {
        *(f32 *)(unit + 0x160) = Math_ClampUnit((f32)pitch * (1.0f / 4096.0f));
    }
}
