#include "game.h"

/* FPSCR.DN=1: a denormal counts as a signed zero (keeps its sign). Applied to every float read from memory and to
 * every arithmetic result. */
static f32 FlushDenormal(f32 x)
{
    union {
        f32 value;
        u32 bits;
    } v;

    v.value = x;
    if ((v.bits & 0x7f800000u) == 0u) {
        v.bits &= 0x80000000u;
    }
    return v.value;
}

static f32 MulDn(f32 a, f32 b)
{
    return FlushDenormal(a * b);
}

static f32 SubDn(f32 a, f32 b)
{
    return FlushDenormal(a - b);
}

/* The three components of a row as they are read from memory. */
static Vec3 ReadRow(const Vec3 *row)
{
    Vec3 value;

    value.x = FlushDenormal(row->x);
    value.y = FlushDenormal(row->y);
    value.z = FlushDenormal(row->z);
    return value;
}

/* dst = v * scale, component by component. */
static void ScaleRow(Vec3 *dst, const Vec3 *v, f32 scale)
{
    Vec3 src = ReadRow(v);
    Vec3 result;

    result.x = MulDn(src.x, scale);
    result.y = MulDn(src.y, scale);
    result.z = MulDn(src.z, scale);
    *dst = result;
}

/* acc = v * scale + acc, component by component (acc and v may be the same memory). */
static void AddScaledRow(Vec3 *acc, const Vec3 *v, f32 scale)
{
    Vec3 src = ReadRow(v);
    Vec3 old = ReadRow(acc);
    Vec3 result;

    result.x = sh4_fmac(scale, src.x, old.x);
    result.y = sh4_fmac(scale, src.y, old.y);
    result.z = sh4_fmac(scale, src.z, old.z);
    *acc = result;
}

/* out = a x b. */
static void CrossRows(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    Vec3 left = ReadRow(a);
    Vec3 right = ReadRow(b);
    Vec3 result;

    result.x = SubDn(MulDn(left.y, right.z), MulDn(left.z, right.y));
    result.y = SubDn(MulDn(left.z, right.x), MulDn(left.x, right.z));
    result.z = SubDn(MulDn(left.x, right.y), MulDn(left.y, right.x));
    *out = result;
}

/* Builds a rotation matrix from two angles (fsca fixed-point angles) and a frame matrix:
 * row 2 is a combination of the frame rows, row 1 is the frame's row 2, row 0 is row1 x row2,
 * rows 0 and 1 are normalized, and the result is transposed in place. */
void Mat3_FromFrameAngles(Mat3 *out, const Mat3 *frame, s32 angle_a, s32 angle_b, f32 unused_fr4, f32 unused_fr5, f32 unused_fr6, f32 unused_fr7, f32 unused_fr8, f32 unused_fr9, f32 unused_fr10, f32 pass_fr11)
{
    f32 sin_a;
    f32 cos_a;
    f32 sin_b;
    f32 cos_b;
    f32 coef_row0;
    f32 coef_row1;
    f32 coef_row2;
    u32 entry_r13;

    (void)unused_fr4;
    (void)unused_fr5;
    (void)unused_fr6;
    (void)unused_fr7;
    (void)unused_fr8;
    (void)unused_fr9;
    (void)unused_fr10;

    entry_r13 = sh4_r(13);

    sh4_fsca(angle_a, &sin_a, &cos_a);
    sh4_fsca(angle_b, &sin_b, &cos_b);

    coef_row0 = -MulDn(cos_a, sin_b);
    coef_row1 = MulDn(cos_a, cos_b);
    coef_row2 = -sin_a;

    ScaleRow(&out->row[2], &frame->row[0], coef_row0);
    AddScaledRow(&out->row[2], &frame->row[1], coef_row1);
    AddScaledRow(&out->row[2], &frame->row[2], coef_row2);

    out->row[1] = frame->row[2];

    CrossRows(&out->row[0], &out->row[1], &out->row[2]);
    sh4_set_r(13, (u32)(uintptr_t)out);
    sh4_set_fr(11, pass_fr11);
    Vec3_Normalize(&out->row[0], &out->row[0]);

    CrossRows(&out->row[1], &out->row[2], &out->row[0]);
    sh4_set_fr(11, pass_fr11);
    Vec3_Normalize(&out->row[1], &out->row[1]);

    Mat3_Transpose(out, out);
    sh4_set_r(13, entry_r13);
}
