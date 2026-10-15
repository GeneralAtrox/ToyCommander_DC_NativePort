/* S43: engine library system (project.json extra_functions); designed by its designer.
 * The motion playback controller LibAnimCtrl (typedef in sdk_lib.h; S44 has its update). JointPose (s04.h) and
 * AnimFile (s32.h) are declared after this header, so they are used here through their struct tags. */
#ifndef S43_H
#define S43_H

struct JointPose;
struct AnimFile;

/* LibAnimCtrl.flags (s03.h names 0x8 ANIM_CTRL_PLAYING and 0x10 ANIM_CTRL_STOPPED). */
#define LIB_ANIM_CTRL_AT_END 0x1      /* the frame just read was the motion's last */
#define LIB_ANIM_CTRL_WRAPPED 0x2     /* the motion passed its end during this update */
#define LIB_ANIM_CTRL_NEW_FRAME 0x4   /* a new key frame was read during this update */
#define LIB_ANIM_CTRL_ONE_SHOT 0x8    /* at the end: set LIB_ANIM_CTRL_HOLD and clear this bit */
#define LIB_ANIM_CTRL_HOLD 0x10       /* stopped: updates keep the last pose and clear the root motion */

#define LIB_ANIM_MAX_JOINTS 31        /* JointPoses in a pose buffer */
#define LIB_ANIM_DEFAULT_JOINTS 30    /* joint_count and joint_max before a motion is set */

/* One key frame's pose: the frame record's duration and flags, then the joint poses. */
typedef struct LibAnimPoseBuf {
    u32 duration;            /* 0x00: ticks to the next frame (AnimFrame word 0) */
    u32 flags;               /* 0x04: AnimFrame word 1 */
    u8 poses[0x2e8];         /* 0x08: LIB_ANIM_MAX_JOINTS JointPoses (LIB_ANIM_POSE_BUF_JOINTS) */
} LibAnimPoseBuf; /* 0x2f0 bytes */

#define LIB_ANIM_POSE_BUF_JOINTS(b) ((struct JointPose *)(b)->poses)

struct LibAnimCtrl {
    u32 flags;               /* 0x000: LIB_ANIM_CTRL_* */
    Transform root;          /* 0x004: root motion of the last update (Lib_AnimCtrlApplyRootMatrix) */
    f32 phase;               /* 0x034: 0..1 between the from and to frames */
    u32 joint_count;         /* 0x038: joints evaluated: min(joint_max, the mesh's joints) (Body code) */
    u32 joint_max;           /* 0x03c: joints in the motion (its first word) */
    LibAnimPoseBuf *from;    /* 0x040: the frame being left (one of bufs) */
    LibAnimPoseBuf *out;     /* 0x044: the blended pose */
    LibAnimPoseBuf *to;      /* 0x048: the frame being approached */
    u32 start_time;          /* 0x04c: time of the from frame */
    u32 frame;               /* 0x050: index of the to frame (Anim_ReadFrame's return for the from frame) */
    u32 next_frame;          /* 0x054: index of the frame read after the to frame */
    u32 frame_duration;      /* 0x058: ticks from the from frame to the to frame */
    struct AnimFile *motion; /* 0x05c */
    LibAnimPoseBuf bufs[3];  /* 0x060 */
    struct AnimFile *blend_motion; /* 0x930: second motion mixed in (Lib_AnimCtrl*Blend); NULL = none */
    f32 blend_weight;        /* 0x934: 1.0f after Lib_AnimCtrlInit */
}; /* 0x938 bytes (LIB_ANIM_CTRL_SIZE) */

#endif
