#include "game.h"

/* Creates the aim joints of an entity: one for each aim joint offset of each layer, placed in the entity's vars.
 * Each joint's two axis nodes are started at zero. The joint pointers are stored 4-byte aligned at mem, and the
 * address after them is returned. */
u8 *Entity_InitAimJoints(Entity *e, u8 *mem)
{
    const EntityDesc *desc = e->desc;
    s32 layer_count = ENTITY_DESC_LAYER_COUNT(desc);
    EntityLayer *layers = ENTITY_LAYERS(e);
    u8 *vars = e->vars;
    AimJoint **joints = (AimJoint **)(((uintptr_t)mem + 3) & ~(uintptr_t)3);
    AimJoint **dst = joints;
    s32 layer_index;

    e->aim_joint_count = 0;
    e->aim_joints = joints;

    for (layer_index = 0; layer_index < layer_count; layer_index++) {
        const EntityLayerDef *def = layers[layer_index].def;
        const u32 *offsets = LAYER_DEF_AIM_JOINT_OFFSETS(def);
        s32 count = def->aim_joint_count;
        s32 joint_index;

        for (joint_index = 0; joint_index < count; joint_index++) {
            AimJoint *joint = (AimJoint *)(vars + def->aim_joint_vars + offsets[joint_index]);

            joint->flags = 0;
            AimNode_Start(&joint->pitch.node, 0, 0, 0);
            AimNode_Start(&joint->yaw.node, 0, 0, 0);
            *dst = joint;
            dst++;
            e->aim_joint_count++;
        }
    }

    return (u8 *)dst;
}
