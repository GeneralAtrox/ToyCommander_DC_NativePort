#include "game.h"

/* 1 when the range is not inside the grid: a min below 0, or a max not above 0. */
s32 GridRange_IsOffGrid(const GridRange *r)
{
    if (r->min_x < 0) {
        return 1;
    }
    if (r->min_y < 0) {
        return 1;
    }
    if (r->min_z < 0) {
        return 1;
    }
    if (r->max_x <= 0) {
        return 1;
    }
    if (r->max_y <= 0) {
        return 1;
    }
    if (r->max_z <= 0) {
        return 1;
    }
    return 0;
}
