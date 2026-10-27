#include "game.h"

/* Seeks a playing animation to `time`: finds the key block that holds it (durations are mixed with the blend
 * motion when one is set), starts the body on that block and updates its controller. Returns 0 when there is
 * no motion or `time` is past the end of the motion. */
u32 Anim_SeekTime(MeshNode *node, u32 time, s32 unused_r6)
{
    RigidBody *body;
    LibAnimCtrl *ctrl;
    AnimFile *motion;
    AnimFile *blend;
    u8 *block;
    u8 *blend_block;
    u32 block_count;
    u32 block_index;
    u32 elapsed;
    u32 block_time;
    u32 block_size;
    f32 weight;
    f32 primary_time;
    f32 mixed;

    (void)unused_r6;

    body = (RigidBody *)node;
    if (node == NULL) {
        return 0;
    }
    ctrl = (LibAnimCtrl *)body->control;
    if (ctrl == NULL) {
        return 0;
    }
    motion = ctrl->motion;
    if (motion == NULL) {
        return 0;
    }

    /* The first block is passed over with its whole size word. */
    block = (u8 *)motion + sizeof(AnimFile);
    block += *(u32 *)block;

    blend = ctrl->blend_motion;
    weight = ctrl->blend_weight;
    blend_block = NULL;
    if (blend != NULL) {
        blend_block = (u8 *)blend + sizeof(AnimFile);
        blend_block += *(u32 *)blend_block;
    }

    block_count = motion->block_count;
    if (block_count == 0) {
        return 0;
    }

    elapsed = 0;
    for (block_index = 0; block_index < block_count; block_index++) {
        /* The last index wraps to the first block; the blend wraps to its first block too. */
        if (block_index == block_count - 1) {
            block = (u8 *)motion + sizeof(AnimFile);
            if (blend != NULL) {
                blend_block = (u8 *)blend + sizeof(AnimFile);
            }
        }

        block_size = block[0];
        block_time = *(u32 *)(block + 4);
        if (blend != NULL) {
            primary_time = (f32)(s32)block_time;
            if ((s32)block_time < 0) {
                primary_time = primary_time + 4294967296.0f;
            }
            mixed = (f32)blend_block[1] * (1.0f - weight);
            mixed = sh4_fmac(weight, primary_time, mixed);
            if (mixed > 2147483648.0f) {
                mixed = mixed - 4294967296.0f;
            }
            block_time = (u32)sh4_ftrc(mixed);
            blend_block += Shc_DivS32(4, blend_block[0]);
        }

        if (elapsed + block_time > time) {
            Body_SetAnimFrame(body, block_index, elapsed);
            Lib_AnimCtrlUpdate(ctrl, time);
            return 1;
        }
        elapsed = elapsed + block_time;
        block += block_size;
    }
    return 0;
}
