/* S13: 3x3 matrix algebra (determinant, adjugate, inverse), rigid-body contact helpers, body motion limits. */
#ifndef S13_H
#define S13_H

/* Vec3, Mat3 and Transform are in common.h; Entity, RigidBody and RigidDynamics in s29.h. S13 has no structs
 * of its own. Two modules carry private copies of the small Vec3 helpers: ShapeVec_* (shape code at
 * 0x8c035xxx) and ContactVec_* (contact code at 0x8c05axxx). They behave like the shared Vec3_* ones.
 * The vectors passed to them may overlap (the checker tries add == v + 4, for example), so read every
 * input component into a local before the first store, then store in the original's order (z, y, x). */

/* Mat3_Invert takes f32 parameters unused_fr4 and pass_fr5 (see s11.h): the original never reads them, but the
 * harness compares fr5 at every call. Pass 0.0f for unused_fr4 and the value the caller has in fr5. */

/* Entity_LimitBodyMotion: speed and spin limits applied to a body each step. */
#define BODY_MAX_SPEED 2.0f       /* |velocity| is scaled down to this */
#define BODY_MAX_SPIN 0.01f       /* |ang_velocity| is scaled down to this */
#define BODY_SPIN_DAMPING -0.002f /* torque = ang_momentum * this */

/* ---- Collision shapes ---- */

/* An object with a collision shape (BodyShape, s29.h). Fields of BodyShape S13 reads that s29.h lacks yet:
 * 0x04 Vec3 center (sphere), 0x14 Vec3 box_center, 0x20 Mat3 box_axes (box). See requests/S13.md. */
typedef struct ShapeObj {
    Transform xform;              /* 0x00 */
    u8 unknown_30[0xc];
    BodyShape *shape;             /* 0x3c */
} ShapeObj;

/* Shape_GetBottom reaches this far below the centre (literal). */
#define SHAPE_BOTTOM_MARGIN 1.1f

/* ---- Contacts between rigid bodies ---- */

/* A contact point. RigidBody fields S13 reads that s29.h lacks yet: 0x4c f32 restitution, 0x50 f32 friction
 * (averaged over the two bodies and clamped to 1). */
typedef struct Contact {
    Vec3 point;                   /* 0x00: world position */
    Vec3 normal;                  /* 0x0c */
    f32 depth;                    /* 0x18: penetration along normal */
    u8 impulse_data[0xc];         /* 0x1c: the impulse Vec3 Contact_ApplyImpulse / Contact_ApplyImpulse2 write */
} Contact; /* 0x28 bytes: the original's collision callers reserve 0x28 (shape tests fill only the first 0x1c) */

#endif
