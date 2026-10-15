#include "game.h"

/* Total size of the collision shapes of a mesh node's body model: its main shape, then the shape list, then one
 * Transform for each entry of the count at 0x40. */
s32 MeshNode_GetShapesSize(const MeshNode *node)
{
    const BodyModel *model;
    const BodyShape *shape;
    s32 count;
    u32 transform_count;
    u32 size;
    u32 total;

    model = (const BodyModel *)node->mesh;
    shape = (const BodyShape *)((const u8 *)model + model->shape_offset);
    total = (u32)BodyShape_GetSize(shape);

    /* BodyModel fields 0x38 (shape count) and 0x3c (shape list offset) are not declared in types.h yet */
    count = *(const s32 *)((const u8 *)model + 0x38);
    shape = (const BodyShape *)((const u8 *)model + *(const u32 *)((const u8 *)model + 0x3c));
    while (count > 0) {
        size = (u32)BodyShape_GetSize(shape);
        total += size;
        shape = (const BodyShape *)((const u8 *)shape + size);
        count--;
    }

    /* BodyModel field 0x40 (transform count) is not declared in types.h yet */
    transform_count = *(const u32 *)((const u8 *)model + 0x40);
    total += transform_count * (u32)sizeof(Transform);
    return (s32)total;
}
