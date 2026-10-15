#include "game.h"

/* out = a + b, component by component. Each row of a Mat3 is a Vec3. The row is summed
 * before it is stored, so out may alias a or b. */
Mat3 *Mat3_Add(Mat3 *out, const Mat3 *a, const Mat3 *b)
{
    s32 row;
    Vec3 sum;

    for (row = 0; row < 3; row++) {
        sum.x = a->row[row].x + b->row[row].x;
        sum.y = a->row[row].y + b->row[row].y;
        sum.z = a->row[row].z + b->row[row].z;
        out->row[row] = sum;
    }
    return out;
}
