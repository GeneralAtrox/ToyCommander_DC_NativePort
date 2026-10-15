#include "game.h"

/* Marks which of the occluder's faces face the camera, then finds its silhouette. */
void Occluder_Update(Occluder *occ)
{
    u32 face;

    for (face = 0; face < (u32)occ->face_count; face++) {
        occ->face_visible[face] = (u32)Occluder_FaceVisible(occ, (s32)face);
    }

    Occluder_BuildSilhouette(occ);
}
