#include "game.h"

/* Sets m to the rotation about the x axis by angle (fsca units: 0x10000 is a full turn). The result is
 * row-major: row 0 is (1, 0, 0), row 1 is (0, cos, -sin), row 2 is (0, sin, cos). */
Mat3 *Mat3_SetRotX(Mat3 *m, s32 angle)
{
    f32 sin_v;
    f32 cos_v;

    sh4_fsca((u32)angle, &sin_v, &cos_v);

    m->row[0].x = 1.0f;
    m->row[0].y = 0.0f;
    m->row[0].z = 0.0f;

    m->row[1].x = 0.0f;
    m->row[1].y = cos_v;
    m->row[1].z = -sin_v;

    m->row[2].x = 0.0f;
    m->row[2].y = sin_v;
    m->row[2].z = cos_v;

    return m;
}
