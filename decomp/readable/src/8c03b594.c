#include "game.h"

/* 1 when the entity has a camera mount set whose view is valid, else 0. */
s32 Entity_HasCamView(Entity *ent)
{
    u8 *ext;
    CamMountSet *mounts;

    ext = (u8 *)ent->ext.base;
    mounts = *(CamMountSet **)(ext + 0x20c);
    if (mounts == 0) {
        return 0;
    }
    return mounts->has_view != 0;
}
