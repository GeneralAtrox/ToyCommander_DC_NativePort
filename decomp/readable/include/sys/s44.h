/* S44: engine library system (project.json extra_functions); designed by its designer.
 * LibAnimCtrl update (s43.h has the struct) and the pose mixer LibPoseMixer (typedef in sdk_lib.h). */
#ifndef S44_H
#define S44_H

#define LIB_POSE_MIXER_MAX_POSES 6

/* A weighted mix of a motion's key frames: Lib_PoseMixerInit copies each frame's pose into poses, and
 * Lib_PoseMixerEvaluate resets pose and adds every pose whose weight is nonzero (JointPoses_AddScaled). */
struct LibPoseMixer {
    u8 pose[0x2e8];          /* 0x0000: the output pose, LIB_ANIM_MAX_JOINTS JointPoses (s04.h) */
    u32 pose_count;          /* 0x02e8: the motion's frame count, at most LIB_POSE_MIXER_MAX_POSES */
    u32 joint_count;         /* 0x02ec: joints evaluated: min(joint_max, the mesh's joints) (Body code) */
    u32 joint_max;           /* 0x02f0: joints in the motion (its first word) */
    u8 poses[LIB_POSE_MIXER_MAX_POSES][0x2e8]; /* 0x02f4: one key frame's JointPoses each */
    f32 weights[LIB_POSE_MIXER_MAX_POSES];     /* 0x1464: the game sets them; 0 = skipped */
}; /* 0x147c bytes (LIB_POSE_MIXER_SIZE) */

#define LIB_POSE_MIXER_POSE(m) ((struct JointPose *)(m)->pose)
#define LIB_POSE_MIXER_POSES(m, i) ((struct JointPose *)(m)->poses[i])

#endif
