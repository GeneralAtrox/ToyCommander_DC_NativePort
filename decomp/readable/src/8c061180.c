#include "game.h"

/* Sets the camera orbit: rotate by the three angles, back off along -Z by distance, then move by target. */
void Camera_SetOrbit(const Vec3 *target, s32 angle_a, s32 angle_b, s32 angle_c, f32 distance)
{
    Xmtrx_LoadRotYXZ(angle_a, angle_b, angle_c);
    Xmtrx_TranslateXyz(0.0f, 0.0f, -distance);
    Xmtrx_AddTranslation(target);
    Camera_UpdateViewTransform();
}
