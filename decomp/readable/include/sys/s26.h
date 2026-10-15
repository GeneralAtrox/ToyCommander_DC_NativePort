/* S26: script-driven entity motion (a motion script moving a transform, by default the entity's body) and
 * entity links set by script ops. Entity and GameWorld are S29's (s29.h comes later in types.h); the macros
 * below read Entity fields S29 has not declared yet (see requests/S26.md). */
#ifndef S26_H
#define S26_H

/* The motion state of an entity (Entity + 0x254; the whole block is ENTITY_MOTION_SIZE bytes, to 0x38c).
 * Entity_EndMotion copies the block to Entity + 0x11c (ENTITY_MOTION_PREV) and clears it. */
typedef struct EntityMotion {
    s32 script_id;           /* 0x00: 1-based index into GameWorld.scripts */
    u32 flags;               /* 0x04: mode + 1 when started (Entity_StartMotion); ENTITY_MOTION_* */
    const u16 *code;         /* 0x08: g_world->scripts[script_id - 1] */
    s32 pc;                  /* 0x0c: 0 at start */
    s32 value_10;            /* 0x10: -1 at start */
    u8 unknown_14[0xc];
    Transform *xf;           /* 0x20: the transform moved; set to the entity's body when NULL at start */
    f32 weight_a;            /* 0x24: set with weight_b by fn_8c02053a (flags bit 0x40 while > 0) */
    f32 weight_b;            /* 0x28 */
    u8 unknown_2c[0x10c];
} EntityMotion; /* ENTITY_MOTION_SIZE (0x138) bytes; Entity embeds two (s29_entity.h) */

/* EntityMotion.flags */
#define ENTITY_MOTION_ON 0x1u      /* the motion runs (Entity_ApplyMotionXform copies xf to the body) */
#define ENTITY_MOTION_FLAG_4 0x4u

#define ENTITY_MOTION(e) ((EntityMotion *)((u8 *)(e) + 0x254))
#define ENTITY_MOTION_PREV(e) ((EntityMotion *)((u8 *)(e) + 0x11c))
#define ENTITY_MOTION_SIZE 0x138u

/* Entity.state_flags bit 0x20: the body was disabled for the motion; Entity_EndMotion clears RIGID_DISABLED. */
#define ENTITY_STATE_MOTION_BODY 0x20u

/* An entity linked to another (kinds 7 and 8; Entity_SetLink); ENTITY_STATE_LINKED is set while linked. */
#define ENTITY_LINK(e) (*(struct Entity **)((u8 *)(e) + 0x98))
#define ENTITY_STATE_LINKED 0x00200000u

/* Two f32 words of EntityExtBase S29 has not declared (inside unknown_15c), cleared by Entity_SetAttach and
 * Entity_EndMotion. */
#define ENTITY_EXT_F15C(x) (*(f32 *)((u8 *)(x) + 0x15c))
#define ENTITY_EXT_F160(x) (*(f32 *)((u8 *)(x) + 0x160))

#endif
