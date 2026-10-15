#include "game.h"

/* Returns 1 when the Y column of m (the y components of its three rows) is within angle of dir,
 * that is when its dot product with dir is not below cos(angle). */
s32 Mat3_ColumnYWithinAngle(const Vec3 *dir, const Mat3 *m, s32 angle)
{
    Vec3 column;
    f32 dot;
    f32 limit;

    Vec3_Init(&column, m->row[0].y, m->row[1].y, m->row[2].y);
    dot = Vec3_Dot(&column, dir);
    limit = Math_Cos(angle);
    if (limit > dot) {
        return 0;
    }
    return 1;
}
