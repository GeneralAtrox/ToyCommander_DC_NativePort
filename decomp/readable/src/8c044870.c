#include "game.h"

/* Returns 1 when the range starts below zero on any axis or is empty or inverted at its far end. */
s32 GridRange_IsOffGrid2(const GridRange *r)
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
