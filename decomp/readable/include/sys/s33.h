/* S33: joint pose arithmetic for the SDK's animation controller and pose mixer (Lib_AnimCtrl*,
 * Lib_PoseMixerEvaluate call these through their literal pools; nothing in the game calls them).
 * The pose type is JointPose (s04.h, 0x18 bytes: Vec3 pos, s16 rot_x / rot_y / rot_z, s16, f32 scale).
 * Angles are blended as plain integers: (s16)(s32)(angle * t) with truncation, no wrap-around.
 * A pose array is [0] the root pose and [1 .. joint_count] the joint poses; the JointPoses_* functions take
 * joint_count first. JointPoses_Lerp skips the root pose; the others include it. */
#ifndef S33_H
#define S33_H

#endif
