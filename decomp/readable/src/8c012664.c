#include "game.h"

/* Bit pattern of a single-precision value, read through a union (no C pointers). */
static u32 F32_Bits(f32 x)
{
    union {
        f32 f;
        u32 u;
    } v;
    v.f = x;
    return v.u;
}

static f32 F32_FromBits(u32 bits)
{
    union {
        f32 f;
        u32 u;
    } v;
    v.u = bits;
    return v.f;
}

/* floor(sqrt(n)) for n < 2^52, bit-pair method. */
static uint64_t Isqrt_U64(uint64_t n)
{
    uint64_t root = 0;
    uint64_t bit = (uint64_t)1 << 50;

    while (bit > n) {
        bit >>= 2;
    }
    while (bit != 0) {
        if (n >= root + bit) {
            n -= root + bit;
            root = (root >> 1) + bit;
        } else {
            root >>= 1;
        }
        bit >>= 2;
    }
    return root;
}

/* Correctly rounded single-precision square root (round to nearest even), as the SH-4 fsqrt gives it.
 * The game has no sqrtf. Zero, subnormal, inf and NaN inputs come back unchanged. */
static f32 Sqrt_F32(f32 x)
{
    u32 bits = F32_Bits(x);
    u32 biased_exp = (bits >> 23) & 0xffu;
    u32 frac = bits & 0x7fffffu;
    s32 exponent;
    uint64_t mant;
    uint64_t scaled;
    uint64_t root;
    uint64_t rem;
    u32 drop;
    u32 q;
    u32 guard;
    int sticky;
    s32 p;

    if (biased_exp == 0xffu || biased_exp == 0u) {
        return x;
    }

    /* x = mant * 2^exponent, with a 24-bit mant and an even exponent. */
    exponent = (s32)biased_exp - 150;
    mant = (uint64_t)(frac | 0x800000u);
    if ((exponent & 1) != 0) {
        mant <<= 1;
        exponent -= 1;
    }

    /* sqrt(x) = root * 2^(exponent / 2 - 13) plus a fraction, root = floor(sqrt(mant * 2^26)). */
    scaled = mant << 26;
    root = Isqrt_U64(scaled);
    rem = scaled - root * root;

    /* Keep 24 bits of root; guard is the bit below them, sticky is set if any lower bit is set. */
    drop = (root >> 25) != 0 ? 2u : 1u;
    q = (u32)(root >> drop);
    guard = (u32)((root >> (drop - 1)) & 1);
    sticky = (root & (((uint64_t)1 << (drop - 1)) - 1)) != 0 || rem != 0;
    if (guard != 0 && (sticky || (q & 1) != 0)) {
        q += 1;
    }

    p = (s32)drop + exponent / 2 - 13;
    if (q == 0x1000000u) {
        q >>= 1;
        p += 1;
    }
    return F32_FromBits(((u32)(p + 150) << 23) | (q & 0x7fffffu));
}

/* Pitch and yaw that aim along dir. The frame rows are the x, y and z axes: pitch is the elevation above the
 * xy plane, yaw is the heading in that plane. */
void CamAngles_FromDir(s32 *out_pitch, s32 *out_yaw, const Vec3 *dir, const Mat3 *frame)
{
    Vec2 angle_dir;
    f32 comp_x;
    f32 comp_y;
    f32 comp_z;
    f32 horiz_len;

    comp_x = Vec3_Dot(dir, &frame->row[0]);
    comp_z = Vec3_Dot(dir, &frame->row[2]);
    comp_y = Vec3_Dot(dir, &frame->row[1]);

    horiz_len = Sqrt_F32(comp_y * comp_y + comp_x * comp_x);

    angle_dir.x = -comp_z;
    angle_dir.y = horiz_len;
    *out_pitch = Math_Vec2ToAngle(&angle_dir);

    angle_dir.x = -comp_x;
    angle_dir.y = comp_y;
    *out_yaw = Math_Vec2ToAngle(&angle_dir);
}
