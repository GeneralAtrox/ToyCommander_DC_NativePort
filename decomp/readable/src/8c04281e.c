#include "game.h"

/* acc = coef + t * acc, component by component. */
static void Spline_HornerStep(Vec3 *acc, const Vec3 *coef, f32 t)
{
    acc->x = t * acc->x + coef->x;
    acc->y = t * acc->y + coef->y;
    acc->z = t * acc->z + coef->z;
}

/* Arc length of the segment: samples the curve every 0.04 in t (from 0.04 to 1.0) and sums the chord lengths. */
void Spline_MeasureLength(Spline *s)
{
    Vec3 point;
    Vec3 prev;
    Vec3 chord;
    f32 t;

    prev = s->p0;
    s->length = 0.0f;
    t = 0.04f;
    while (t < 1.02f) {
        /* point = p0 + t * (c1 + t * (c2 + t * c3)); the last step is the SplineVec_MulAdd call. */
        point = s->c3;
        Spline_HornerStep(&point, &s->c2, t);
        Spline_HornerStep(&point, &s->c1, t);
        SplineVec_MulAdd(&point, &s->p0, &point, t);

        SplineVec_Sub(&chord, &point, &prev);
        s->length = s->length + sh4_fsqrt_rm(Vec3_LengthSq(&chord));
        prev = point;
        t = t + 0.04f;
    }
}
