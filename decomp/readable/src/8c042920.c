#include "game.h"

/* Rebuilds the cubic segment between keys[1] and keys[2] from the four key transforms: the turn angles at both
 * ends, the tangents, the coefficients p0 + t * (c1 + t * (c2 + t * c3)), and the arc length. */
void Spline_Rebuild(Spline *s, f32 unused_fr4, f32 pass_fr5)
{
    Vec3 prev_tangent;
    Vec3 chord;
    Vec3 chord_x3;
    Vec3 prev_tangent_x2;
    Mat3 rot_t;

    (void)unused_fr4;
    (void)pass_fr5;

    s->turn_next = Spline_TurnAngle(&s->keys[1].pos, &s->keys[2].pos, &s->keys[3].pos);
    s->turn_prev = Spline_TurnAngle(&s->keys[0].pos, &s->keys[1].pos, &s->keys[2].pos);

    Spline_Tangent(&s->tangent, &s->keys[1].pos, &s->keys[2].pos, &s->keys[3].pos,
                   0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);

    /* With no movement from the previous key, the tangent comes from the key's rotation: its z axis. */
    if (SplineVec_Equal(&s->keys[0].pos, &s->keys[1].pos) == 0) {
        Spline_Tangent(&prev_tangent, &s->keys[0].pos, &s->keys[1].pos, &s->keys[2].pos,
                       0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    } else {
        Mat3_Transpose(&rot_t, &s->keys[1].rot);
        prev_tangent = rot_t.row[2];
    }

    SplineVec_Sub(&chord, &s->keys[2].pos, &s->keys[1].pos);

    s->p0 = s->keys[1].pos;
    s->c1 = prev_tangent;

    SplineVec_Scale(&chord_x3, &chord, 3.0f);
    SplineVec_Scale(&prev_tangent_x2, &prev_tangent, 2.0f);
    SplineVec_Sub(&s->c2, &chord_x3, &s->tangent);
    SplineVec_SubFrom(&s->c2, &prev_tangent_x2);

    SplineVec_Scale(&chord_x3, &chord, 2.0f);
    SplineVec_Add(&s->c3, &s->tangent, &prev_tangent);
    SplineVec_SubFrom(&s->c3, &chord_x3);

    Spline_MeasureLength(s);
}
