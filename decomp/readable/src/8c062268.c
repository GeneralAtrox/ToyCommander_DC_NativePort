#include "game.h"

/* Transforms one direction by XMTRX. The 4th ftrv input is not zero: carry[] holds the 4th output of the
 * previous vector with the same parity (0 at the start), as the original code does. Vec3 is stored reversed. */
static Vec3 transform_dir(const Vec3 *in, f32 *carry)
{
    f32 v[4];
    Vec3 result;

    v[0] = in->z;
    v[1] = in->y;
    v[2] = in->x;
    v[3] = *carry;
    sh4_ftrv(v);
    *carry = v[3];
    result.x = v[2];
    result.y = v[1];
    result.z = v[0];
    return result;
}

/* Transforms count directions from *src into *dst and moves both cursors past them. Each output is written
 * one vector late, after the next input is read, as in the original (matters when the buffers overlap). */
void Xmtrx_TransformDirs(Vec3 **dst, const Vec3 **src, s32 count)
{
    Vec3 *out;
    const Vec3 *in;
    Vec3 prev = { 0.0f, 0.0f, 0.0f };
    Vec3 result;
    f32 carry[2] = { 0.0f, 0.0f };
    s32 i;

    if (count == 0) {
        return;
    }
    out = *dst;
    in = *src;
    for (i = 0; i < count; i++) {
        result = transform_dir(&in[i], &carry[i & 1]);
        if (i > 0) {
            out[i - 1] = prev;
        }
        prev = result;
    }
    out[count - 1] = prev;
    *dst = out + count;
    *src = in + count;
}
