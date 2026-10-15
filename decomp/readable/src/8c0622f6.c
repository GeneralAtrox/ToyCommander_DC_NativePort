#include "game.h"

/* Sets m to a uniform scale matrix: scale on the diagonal, zero elsewhere. */
Mat3 *Mat3_SetScale(Mat3 *m, f32 scale)
{
    m->row[0].x = scale;
    m->row[0].y = 0.0f;
    m->row[0].z = 0.0f;
    m->row[1].x = 0.0f;
    m->row[1].y = scale;
    m->row[1].z = 0.0f;
    m->row[2].x = 0.0f;
    m->row[2].y = 0.0f;
    m->row[2].z = scale;
    return m;
}
