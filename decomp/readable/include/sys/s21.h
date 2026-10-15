/* S21: projections (perspective / orthographic), viewport lookup and camera projection setup. */
#ifndef S21_H
#define S21_H

/* Entity, GameWorld and Viewport are in s29.h (included later): use them by pointer here. Viewport embeds two
 * Projections (at 0x0c and 0x38) and GameWorld one (at 0x14); see readable/requests/S21.md. */

/* A camera projection and its screen rectangle. Projection_SetPerspective and Projection_SetOrtho fill it,
 * Projection_Apply makes it current. */
typedef struct Projection {
    u32 size;                /* 0x00: PROJECTION_SIZE, set by Projection_Apply */
    s32 x;                   /* 0x04: screen rectangle, pixels */
    s32 y;                   /* 0x08 */
    s32 width;               /* 0x0c */
    s32 height;              /* 0x10 */
    f32 offset_x;            /* 0x14: -width / 2 (Projection_Apply) */
    f32 offset_y;            /* 0x18: -height / 2 */
    f32 scale_x;             /* 0x1c: perspective: 2 tan(fov / 2) * aspect * width / height */
    f32 scale_y;             /* 0x20: perspective: 2 tan(fov / 2) */
    f32 near_z;              /* 0x24 */
    f32 far_z;               /* 0x28 */
} Projection; /* 0x2c bytes */

#define PROJECTION_SIZE 0x2c

/* Projection_SetPerspective arguments used by the game (literals). */
#define PROJ_DEFAULT_FOV 9000         /* 16-bit angle, about 49.4 degrees */
#define PROJ_DEFAULT_NEAR 10.0f
#define PROJ_DEFAULT_FAR 1000000.0f

/* Viewport.flags: a viewport is in use when any of VIEWPORT_IN_USE is set. */
#define VIEWPORT_ACTIVE 0x1u
#define VIEWPORT_FLAG_2 0x2u
#define VIEWPORT_PLAYER 0x8u          /* Viewport_GetPlayer counts these */
#define VIEWPORT_IN_USE 0xbu

/* Viewport field 0x88: how the followed entity is viewed (Viewport_SetFollowMode), by entity kind. */
#define VIEW_FOLLOW_KIND10 1
#define VIEW_FOLLOW_KIND11 2
#define VIEW_FOLLOW_KIND12 3

/* The inset projection of a viewport (Viewport_SetupProjections): a 128 x 128 square centred horizontally. */
#define VIEW_INSET_SIZE 0x80

/* g_gameMode value for which Viewport_ForPlayer returns the n-th VIEWPORT_PLAYER viewport. */
#define GAME_MODE_PLAYER_VIEWS 2

/* Viewport_ResetCamera literal for field 0x24c. */
#define VIEW_RESET_24C 8192.0f

#endif
