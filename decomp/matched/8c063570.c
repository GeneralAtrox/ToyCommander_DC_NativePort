#include "tc_rt.h"

void fn_8c063570(void)
{
    f32 fr12;

    fr12 = 0.0f;                        /* fldi0 fr12 */
    sh4_set_fr(12, fr12);
    sh4_set_fr(13, fr12);               /* fmov fr12,fr13 */
    sh4_set_fr(14, fr12);               /* _fmov fr12,fr14 (delay slot of rts) */
}
