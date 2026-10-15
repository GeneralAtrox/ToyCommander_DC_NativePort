#include "game.h"

/* Component-wise a + b, one float addition per component. */
static Vec3 box_vec_add(Vec3 a, Vec3 b)
{
    Vec3 sum;

    sum.x = a.x + b.x;
    sum.y = a.y + b.y;
    sum.z = a.z + b.z;
    return sum;
}

/* Component-wise a - b, one float subtraction per component. */
static Vec3 box_vec_sub(Vec3 a, Vec3 b)
{
    Vec3 diff;

    diff.x = a.x - b.x;
    diff.y = a.y - b.y;
    diff.z = a.z - b.z;
    return diff;
}

/* Writes the 8 corners of a box: its centre plus each sign combination of the axes, each axis scaled by its
 * half size. Corners 0..3 are on the +axes[2] side, 4..7 on the -axes[2] side; within a side the (axes[0],
 * axes[1]) signs go (-,-), (-,+), (+,+), (+,-). The scaled axes start zeroed, so the corners are defined
 * even where Mat3_ScaleRows leaves its output alone. */
void Box_GetCorners(Vec3 *corners, const Mat3 *axes, const Vec3 *half_size, const Vec3 *center)
{
    Mat3 scaled = {0};
    Vec3 front;
    Vec3 back;
    Vec3 sum;
    Vec3 diff;

    Mat3_ScaleRows(&scaled, axes, half_size);
    front = box_vec_add(*center, scaled.row[2]);
    sum = box_vec_add(scaled.row[0], scaled.row[1]);
    diff = box_vec_sub(scaled.row[0], scaled.row[1]);

    corners[0] = box_vec_sub(front, sum);
    corners[1] = box_vec_sub(front, diff);
    corners[2] = box_vec_add(front, sum);
    corners[3] = box_vec_add(front, diff);

    /* The back corners read the centre again: corners may overlap it. */
    back = box_vec_sub(*center, scaled.row[2]);
    corners[4] = box_vec_sub(back, sum);
    corners[5] = box_vec_sub(back, diff);
    corners[6] = box_vec_add(back, sum);
    corners[7] = box_vec_add(back, diff);
}
