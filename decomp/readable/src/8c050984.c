#include "game.h"

/* The key list of a motion (LibAnimCtrl +0x5c): the key count is at +4, the keys start at +8. */
static u8 *Anim_Motion(LibAnimCtrl *ctrl)
{
    return *(u8 **)((u8 *)ctrl + 0x5c);
}

/* The blend motion (LibAnimCtrl +0x930), a key list in the same layout, or NULL. */
static u8 *Anim_BlendMotion(LibAnimCtrl *ctrl)
{
    return *(u8 **)((u8 *)ctrl + 0x930);
}

/* The blend weight (LibAnimCtrl +0x934). */
static f32 Anim_BlendWeight(LibAnimCtrl *ctrl)
{
    return *(f32 *)((u8 *)ctrl + 0x934);
}

static u32 Motion_KeyCount(const u8 *motion)
{
    return *(const u32 *)(motion + 4);
}

/* A key starts with its size in bytes (the next key follows it); its time is the word at +4. */
static u32 Key_Time(const u8 *key)
{
    return *(const u32 *)(key + 4);
}

/* A key's time mixed with a blend value: the time is scaled by the weight, the blend value by 1 - weight.
 * The times are unsigned words, so the float is folded back into the signed range before truncation. */
static u32 Key_MixTime(f32 weight, u32 key_time, u8 blend_value)
{
    f32 time_f;
    f32 mixed;

    time_f = (f32)(s32)key_time;
    if ((s32)key_time < 0) {
        time_f = time_f + 4294967296.0f;
    }
    mixed = weight * time_f + (f32)blend_value * (1.0f - weight);
    if (mixed > 2147483648.0f) {
        mixed = mixed + (-4294967296.0f);
    }
    return (u32)sh4_ftrc(mixed);
}

/* Sets the node to the motion key that holds time and advances the anim controller to time. With a blend motion,
 * each key's time is mixed with the blend motion's key of the same index. Returns 1 when time falls inside a key,
 * 0 when there is no motion or its keys end before time. */
u32 Anim_SeekTime(MeshNode *node, u32 time, s32 unused_r6)
{
    LibAnimCtrl *ctrl;
    u8 *motion;
    u8 *key;
    u8 *blend;
    u8 *blend_key;
    u32 key_index;
    u32 elapsed;
    u32 key_time;
    s32 blend_step;

    (void)unused_r6;

    if (node == NULL) {
        return 0;
    }
    ctrl = (LibAnimCtrl *)node->data_38;
    if (ctrl == NULL) {
        return 0;
    }
    motion = Anim_Motion(ctrl);
    if (motion == NULL) {
        return 0;
    }
    if (Motion_KeyCount(motion) == 0) {
        return 0;
    }

    /* The first key is passed over here: the loop reaches it again on the last pass. */
    key = motion + 8;
    key = key + *(u32 *)key;

    blend_key = NULL;
    blend = Anim_BlendMotion(ctrl);
    if (blend != NULL) {
        blend_key = blend + 8;
        blend_key = blend_key + *(u32 *)blend_key;
    }

    key_index = 0;
    elapsed = 0;
    for (;;) {
        if (key_index == Motion_KeyCount(Anim_Motion(ctrl)) - 1) {
            key = Anim_Motion(ctrl) + 8;
        }
        key_time = Key_Time(key);
        blend = Anim_BlendMotion(ctrl);
        key = key + *key;

        if (blend != NULL) {
            if (key_index == Motion_KeyCount(Anim_Motion(ctrl)) - 1) {
                blend_key = Anim_BlendMotion(ctrl) + 8;
            }
            key_time = Key_MixTime(Anim_BlendWeight(ctrl), key_time, blend_key[1]);
            blend_step = Shc_DivS32(4, blend_key[0]);
            blend_key = blend_key + blend_step;
        }

        if (elapsed + key_time > time) {
            (void)Body_SetAnimFrame((RigidBody *)node, key_index, elapsed);
            Lib_AnimCtrlUpdate(ctrl, time);
            return 1;
        }

        key_index = key_index + 1;
        elapsed = elapsed + key_time;
        if (key_index >= Motion_KeyCount(Anim_Motion(ctrl))) {
            return 0;
        }
    }
}
