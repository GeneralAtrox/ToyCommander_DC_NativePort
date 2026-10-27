#include "game.h"

/* Scales a stick vector (x, y) out to the unit square: the length is taken in the
 * unit circle, and a vector shorter than min_length or at least 1 is left alone. */
void Input_SquareStick(f32 *x, f32 *y)
{
    const f32 min_length = 1e-06f;
    f32 ax;
    f32 ay;
    f32 length;
    f32 ratio;
    f32 scale;

    ax = (*x < 0.0f) ? -*x : *x;
    ay = (*y < 0.0f) ? -*y : *y;
    length = sh4_fsqrt_rm(sh4_fmac(ay, ay, ax * ax));
    if (min_length > length) {
        return;
    }
    if (!(1.0f > length)) {
        return;
    }

    ratio = (ax > ay) ? (ay / ax) : (ax / ay);
    scale = sh4_fsqrt_rm(sh4_fmac(ratio, ratio, 1.0f));
    *x = *x * scale;
    *y = *y * scale;
}
