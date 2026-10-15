/* Types shared by several systems (small value types). A system header that needs another system's struct
 * uses it by pointer (struct Tag *), or asks for it to move here. */
#ifndef COMMON_H
#define COMMON_H

typedef struct Vec2 {
    f32 x, y;
} Vec2;

typedef struct UvRect {
    f32 u0, v0, u1, v1;
} UvRect;

typedef struct ColorRgbF {
    f32 r, g, b;
} ColorRgbF;

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

/* A 3x3 matrix stored row by row; each row is a Vec3. */
typedef struct Mat3 {
    Vec3 row[3];
} Mat3; /* 0x24 bytes */

/* A rotation quaternion; x, y, z come first, so (const Vec3 *)q is its vector part.
 * Quat_Dot: store the w product in an f32 local before adding it (a returned `x + y * z` keeps extra precision
 * in the x86 build and gives -0 where the SH-4 gives +0). */
typedef struct Quat {
    f32 x, y, z, w;
} Quat;

/* A rotation and a position: the pose of a rigid body. */
typedef struct Transform {
    Mat3 rot;
    Vec3 pos;
} Transform; /* 0x30 bytes */

#endif
