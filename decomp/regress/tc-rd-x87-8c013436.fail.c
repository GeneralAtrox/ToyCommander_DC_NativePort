/* BROKEN CONTROL: the square is scaled by 1.0000001f, one rounding step away for most inputs. */
#include "tc_rt.h"

f32 fn_8c013436(f32 param_fr4)
{
    f32 fr0 = param_fr4;
    fr0 = fr0 * param_fr4 * 1.0000001f;
    return fr0;
}
