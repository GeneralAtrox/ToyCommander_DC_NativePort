#include "game.h"

/* Returns an entity's camera view angles, negated, through out_a and out_b, and a word of its camera source
 * through out_c. Returns 0 and writes nothing when the entity has no valid view. */
s32 Entity_GetCamView(Entity *ent, s32 *out_a, s32 *out_b, u32 *out_c)
{
    EntityExtBase *ext = ent->ext.base;
    /* EntityExtBase does not declare the camera mounts (0x20c) or the camera source (0x210) yet. */
    CamMountSet *mounts = *(CamMountSet **)((u8 *)ext + 0x20c);
    u8 *source;
    u8 *source_data;
    CamView *view;

    if (mounts == 0) {
        return 0;
    }
    if (mounts->has_view == 0u) {
        return 0;
    }

    source = *(u8 **)((u8 *)ext + 0x210);
    source_data = *(u8 **)(source + 0x34);
    *out_c = *(u32 *)(source_data + 0xc);

    view = mounts->view;
    *out_a = (s32)(0u - (u32)view->angle_a);
    *out_b = (s32)(0u - (u32)view->angle_b);
    return 1;
}
