#include "game.h"

/* out = a * transpose(b): out->row[i] gets the dot product of a->row[i] with each b->row[j].
 * All nine dots are computed before out is written, so out may alias a or b. The dots are
 * computed last pair first, as the original does. */
Mat3 *Mat3_MulTransposed(Mat3 *out, const Mat3 *a, const Mat3 *b)
{
    f32 dot[3][3];
    s32 i;
    s32 j;

    for (i = 2; i >= 0; i--) {
        for (j = 2; j >= 0; j--) {
            dot[i][j] = Vec3_Dot(&a->row[i], &b->row[j]);
        }
    }

    for (i = 0; i < 3; i++) {
        out->row[i].x = dot[i][0];
        out->row[i].y = dot[i][1];
        out->row[i].z = dot[i][2];
    }

    return out;
}
