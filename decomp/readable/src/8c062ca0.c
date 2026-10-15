#include "game.h"

/* Sets m to the rotation about the Y axis by angle (the fixed-point angle that sh4_fsca takes). */
Mat3 *Mat3_SetRotY(Mat3 *m, s32 angle)
{
    f32 sin_value = 0.0f;
    f32 cos_value = 0.0f;

    sh4_fsca((u32)angle, &sin_value, &cos_value);
    m->row[0].x = cos_value;
    m->row[0].y = 0.0f;
    m->row[0].z = sin_value;
    m->row[1].x = 0.0f;
    m->row[1].y = 1.0f;
    m->row[1].z = 0.0f;
    m->row[2].x = -sin_value;
    m->row[2].y = 0.0f;
    m->row[2].z = cos_value;
    return m;
}
