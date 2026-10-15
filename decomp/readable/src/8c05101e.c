#include "game.h"

/* Scales the first vector of a pair in place; the second vector is left alone. */
static void Vec3Pair_ScaleFirstVec(Vec3Pair *pair, f32 scale)
{
    pair->first.z = pair->first.z * scale;
    pair->first.y = pair->first.y * scale;
    pair->first.x = pair->first.x * scale;
}

/* Scales the first vector of pairs[0] and of the next `last` pairs (pairs[1]..pairs[last]). */
void Vec3Pair_ScaleFirst(u32 last, Vec3Pair *pairs, f32 scale)
{
    u32 i;

    Vec3Pair_ScaleFirstVec(&pairs[0], scale);
    for (i = 0; i < last; i++) {
        Vec3Pair_ScaleFirstVec(&pairs[i + 1], scale);
    }
}
