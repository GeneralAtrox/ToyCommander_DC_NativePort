#include "game.h"

/* Moves a point along the spline by s->step of arc length, then writes its position to out_pos and its
 * orientation to out_rot. The curve is sampled in steps of 0.04 of t, summing the chord lengths, until the
 * step is reached; t is then interpolated inside the last chord. If the curve ends first, nothing is written. */
s32 Spline_Advance(Vec3 *out_pos, Mat3 *out_rot, Spline *s)
{
    Vec3 prev = s->p0;
    Vec3 point;
    Vec3 delta;
    Vec3 *forward = &out_rot->row[2];
    f32 t = 0.04f;
    f32 traveled = 0.0f;
    f32 prev_traveled;
    f32 need;
    f32 seg_len;
    f32 frac;

    while (t < 1.02f) {
        /* point = p0 + t * (c1 + t * (c2 + t * c3)) */
        SplineVec_MulAdd(&point, &s->c2, &s->c3, t);
        SplineVec_MulAdd(&point, &s->c1, &point, t);
        SplineVec_MulAdd(&point, &s->p0, &point, t);
        SplineVec_Sub(&delta, &point, &prev);

        prev_traveled = traveled;
        traveled = traveled + SplineVec_Length(&delta);
        if (s->step > traveled) {
            prev = point;
            t = t + 0.04f;
            continue;
        }

        /* The step ends inside the last chord: take the matching fraction of the sampling step back from t. */
        need = s->step - prev_traveled;
        seg_len = traveled - prev_traveled;
        frac = need / seg_len;
        frac = frac - 1.0f;
        t = sh4_fmac(0.04f, frac, t);

        SplineVec_MulAdd(out_pos, &s->c2, &s->c3, t);
        SplineVec_MulAdd(out_pos, &s->c1, out_pos, t);
        SplineVec_MulAdd(out_pos, &s->p0, out_pos, t);

        /* forward = c1 + 2t * (c2 + 1.5t * c3), the derivative of the curve at t. The up vector reuses
         * delta's storage, as the original does. */
        SplineVec_Set(&delta, 0.0f, 1.0f, 0.0f);
        SplineVec_MulAdd(forward, &s->c2, &s->c3, t * 1.5f);
        SplineVec_MulAdd(forward, &s->c1, forward, t * 2.0f);
        Mat3_FromForwardUp(out_rot, forward, &delta);
        return 1;
    }
    return 1;
}
