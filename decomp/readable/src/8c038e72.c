#include "game.h"

/* Returns 0 if some active occluder with silhouette edges hides the box, else 1. */
s32 Occluders_BoxVisible(const Vec3 *corners)
{
    s32 count;
    s32 i;

    count = g_activeOccluderCount;
    for (i = 0; i < count; i++) {
        Occluder *occ = g_activeOccluders[i];

        if (occ->edge_count > 0) {
            if (Occluder_HidesBox(occ, corners) != 0) {
                return 0;
            }
        }
    }
    return 1;
}
