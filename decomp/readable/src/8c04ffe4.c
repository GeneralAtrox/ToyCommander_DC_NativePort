#include "game.h"

/* Size in bytes of one record of the given type in an animation block. Unknown types use the pose size. */
s32 Anim_RecordSize(s32 type)
{
    switch (type) {
    case ANIM_REC_FLAGS:
        return 8;
    case ANIM_REC_200:
    case ANIM_REC_202:
    case ANIM_REC_203:
        return 12;
    case ANIM_REC_POSE:
    case ANIM_REC_BITS:
    default:
        return 4;
    }
}
