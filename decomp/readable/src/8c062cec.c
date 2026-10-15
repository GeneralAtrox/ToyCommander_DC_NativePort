#include "game.h"

/* Sets m to a rotation about Z by angle (a 16-bit binary angle, ANGLE_FULL_TURN per turn). Returns m. */
Mat3 *Mat3_SetRotZ(Mat3 *m, s32 angle)
{
    f32 sine;
    f32 cosine;

    sh4_fsca((u32)angle, &sine, &cosine);
    m->row[0].x = cosine;
    m->row[0].y = -sine;
    m->row[0].z = 0.0f;
    m->row[1].x = sine;
    m->row[1].y = cosine;
    m->row[1].z = 0.0f;
    m->row[2].x = 0.0f;
    m->row[2].y = 0.0f;
    m->row[2].z = 1.0f;
    return m;
}
