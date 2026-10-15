#include "game.h"

/* Fits a box's bounding sphere: the centre is copied from the box centre, the radius is the half-size length. */
void Shape_FitBoxBound(BoxBody *box)
{
    f32 half_len_sq;

    box->bound.center = box->center;
    half_len_sq = Vec3_LengthSq(&box->half_size);
    box->bound.radius = sh4_fsqrt_rm(half_len_sq);
}
