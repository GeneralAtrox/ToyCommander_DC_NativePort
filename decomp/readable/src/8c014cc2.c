#include "game.h"

/* Adds add to v in place, component-wise. Returns v. */
Vec2 *Vec2_AddTo(Vec2 *v, const Vec2 *add)
{
    v->x += add->x;
    v->y += add->y;
    return v;
}
