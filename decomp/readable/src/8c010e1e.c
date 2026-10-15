#include "game.h"

/* The update argument of a world object: 0 when its mesh node has no update data, else the word at +0x44 of
 * that data plus 8. */
s32 WorldObject_GetUpdateArg(const WorldObject *obj)
{
    u8 *update_data = MESH_NODE_DATA_38(WORLD_OBJECT_NODE(obj));

    if (update_data == 0) {
        return 0;
    }
    return (s32)(*(u32 *)(update_data + 0x44) + 8u);
}
