#include "game.h"

/* Writes the point of segment a-b nearest to point into out. The accumulator holds the segment
 * direction b - a; t is the projection parameter, clamped to the end points. */
void Lib_ClosestPointOnSegment(f32 *out, const f32 *point, const f32 *a, const f32 *b)
{
    f32 projection;
    f32 lengthSq;
    f32 t;

    VecAcc_Load((const Vec3 *)b);
    VecAcc_Sub((const Vec3 *)a);
    projection = VecAcc_DotDiff((const Vec3 *)point, (const Vec3 *)a);

    if (projection > 0.0f) {
        lengthSq = VecAcc_LengthSq();
        if (lengthSq > projection) {
            t = projection / lengthSq;
            VecAcc_Scale(t);
            VecAcc_Add((const Vec3 *)a);
            VecAcc_Store((Vec3 *)out);
            return;
        }
        *(Vec3 *)out = *(const Vec3 *)b;
        return;
    }
    *(Vec3 *)out = *(const Vec3 *)a;
}
