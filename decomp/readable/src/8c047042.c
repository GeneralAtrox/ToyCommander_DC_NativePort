#include "game.h"

/* The nearest entity the ray from `from` to `to` hits, skipping `ignore`; NULL when it hits nothing. */
Entity *Grid_RayHitEntity(Entity *ignore, const Vec3 *from, const Vec3 *to, f32 pass_fr4, f32 pass_fr5)
{
    GridQuery query = {0};

    Grid_RayQuery(&query, ignore, from, to, pass_fr4, pass_fr5);
    return (Entity *)(uintptr_t)query.hit;
}
