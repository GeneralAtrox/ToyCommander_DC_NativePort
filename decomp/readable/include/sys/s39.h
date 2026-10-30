/* S39: engine library odds and ends (stream seek, token lists, fog table, graphics hooks, screen pixel read)
 * and the window system core: window create / destroy / stacking, item lookup and state, mouse tracking and
 * event polling, minimize / maximize, message boxes. LibWindow is in sdk_lib.h; its items are LibWinItem.
 * A window is laid out on a grid of cells LIB_WINDOW_CELL_SCALE times the default font's glyph size. */
#ifndef S39_H
#define S39_H

/* ---- graphics hooks ---- */

/* g_screenReadPixelFn (Lib_GfxInstallHooks installs Lib_ScreenReadPixel): ARGB of the frame buffer pixel. */
typedef u32 (*LibReadPixelFn)(f32 x, f32 y);

/* One vertex of the background plane Lib_GfxResetWithBgColor recolours (a Kamui type-0 vertex). */
typedef struct LibBgVertex {
    u32 pcw;                 /* 0x00: parameter control word (0xe0000000: vertex, end of strip) */
    f32 x;                   /* 0x04 */
    f32 y;                   /* 0x08 */
    f32 inv_w;               /* 0x0c: 1e-9 (farthest) */
    u32 unknown_10[2];
    u32 argb;                /* 0x18: the background colour */
    u32 unknown_1c;
} LibBgVertex; /* 0x20 bytes */

/* The background plane passed to 8c089a04 (plane, 0, 0x20 = vertex size): three vertex pointers. The
 * polygon header that follows at 0x8c0ad690 is S55's g_libModVolHeader. */
typedef struct LibBgPlane {
    LibBgVertex *verts[3];   /* 0x00: g_libBgVerts */
} LibBgPlane; /* 0x0c bytes */

/* ---- window items ---- */

/* A window item (LibWindow.items). */
struct LibWinItem {
    f32 rect[4];             /* 0x00: x0, y0, x1, y1 in screen pixels */
    u32 type;                /* 0x10: LIB_ITEM_* */
    u32 style;               /* 0x14: LIB_ITEM_STYLE_* */
    u32 state;               /* 0x18: LIB_ITEM_STATE_VISIBLE */
    s32 id;                  /* 0x1c: the caller's id or LIB_WINDOW_ID_* */
    void *data;              /* 0x20: text, or the control's data */
    void *texture;           /* 0x24: StripHead with LIB_ITEM_STYLE_TEXTURED; buffer; or child items */
    void *target;            /* 0x28: u32 the item writes (value items), or the saved rect (LibWinItemSavedRect) */
    u32 mask;                /* 0x2c: bits of *target, or the child count */
    union {
        u32 unknown_30;
        f32 *fvalue;         /* 0x30: the f32 a slider, gauge or value item shows */
    };
    u32 extra;               /* 0x34: f32 limit, the saved style, or the owner control (LibFileBrowser) */
    u32 color;               /* 0x38 */
    u32 color2;              /* 0x3c: also the list-box text colour when LibListView has none */
    u32 color_normal;        /* 0x40: color while not pressed */
    u32 color2_normal;       /* 0x44 */
    void (*draw_fn)(LibWindow *window, s32 itemId); /* 0x48: custom drawer (a LibWinItemDrawFn, s41.h)
                             * Lib_WindowDrawItemCustom calls, clipped to the item; NULL = none */
    s32 value;               /* 0x4c */
    u32 radio_group;         /* 0x50: mask of the items that clear when this one is selected */
}; /* 0x54 bytes */

/* The rectangle and size a minimized or maximized window returns to. */
typedef struct LibWinItemSavedRect {
    f32 rect[4];
    s32 cols;
    s32 rows;
} LibWinItemSavedRect; /* 0x18 bytes */

/* LibWindow.key_handlers: a key and what to call when it is pressed (Lib_WindowDispatchKey). */
typedef struct LibWindowKeyHandler {
    s32 key;
    LibWindowEventFn fn;
} LibWindowKeyHandler;

/* More item types (sdk_lib.h has TEXT, VALUE, FIELD, SCROLLBAR, LISTBOX). */
#define LIB_ITEM_BUTTON 0x1
#define LIB_ITEM_RADIO LIB_ITEM_VALUE /* a value item with a radio_group */

/* LibWinItem.style. */
#define LIB_ITEM_STYLE_PRESSED 0x1
#define LIB_ITEM_STYLE_NO_PRESS 0x2
#define LIB_ITEM_STYLE_DISABLED 0x400
#define LIB_ITEM_STYLE_TEXTURED 0x40000 /* texture holds a StripHead */

#define LIB_ITEM_STATE_VISIBLE 0x4

/* Ids of the items a window makes for itself. */
#define LIB_WINDOW_ID_TITLE 0x70000000
#define LIB_WINDOW_ID_CLIENT 0x70000001
#define LIB_WINDOW_ID_CLOSE 0x70000003
#define LIB_WINDOW_ID_GRIP 0x70000005
#define LIB_WINDOW_ID_6 0x70000006
#define LIB_WINDOW_ID_MAXIMIZE 0x70000007

/* Item search results (Lib_WindowHitTestItem, g_libPressedItemId). */
#define LIB_WINDOW_HIT_NONE (-1)    /* inside the window, on no item */
#define LIB_WINDOW_HIT_OUTSIDE (-2)

/* ---- windows ---- */

/* LibWindow.style (Lib_WindowCreate's style). */
#define LIB_WINDOW_STYLE_TITLE 0x2
#define LIB_WINDOW_STYLE_RIGHT 0x8        /* placed from the right edge */
#define LIB_WINDOW_STYLE_BOTTOM 0x20      /* placed from the bottom edge */
#define LIB_WINDOW_STYLE_NUMBERED 0x40    /* a title already in use gets " (n)" (g_strWindowTitleCount) */
#define LIB_WINDOW_STYLE_CLOSE_BOX 0x80
#define LIB_WINDOW_STYLE_GRIP 0x100       /* resize grip in the bottom-right cell */
#define LIB_WINDOW_STYLE_CLOSED 0x400     /* set by the close box */
#define LIB_WINDOW_STYLE_MAXIMIZE 0x4000
#define LIB_WINDOW_STYLE_NOTIFY 0x8000
#define LIB_WINDOW_STYLE_CLIENT 0x10000   /* items live in a client container item */
#define LIB_WINDOW_STYLE_SKIN 0x20000     /* skinned frame: Lib_WindowCreate loads g_libWindowSkinHeads,
                                           * Lib_WindowDraw adds the bevelled grip box (Lib_WindowDrawGripBox) */

/* LibWindow.state. */
#define LIB_WINDOW_STATE_FILE_DIALOG 0x1
#define LIB_WINDOW_STATE_VISIBLE 0x4
#define LIB_WINDOW_STATE_AUTO_COLS 0x8
#define LIB_WINDOW_STATE_AUTO_ROWS 0x10

#define LIB_WINDOW_POS_CENTER (-32768.0f) /* Lib_WindowMoveTo / Lib_WindowPlace: centre on that axis */
#define LIB_WINDOW_CELL_SCALE 2           /* cell = default font glyph size * 2 */
#define LIB_WINDOW_SKIN_COUNT 3
#define LIB_WINDOW_TEXT_BUF_BYTES 2000

/* g_libWindowCursorMode: the cursor shown while dragging. */
#define LIB_WINDOW_CURSOR_NORMAL 0
#define LIB_WINDOW_CURSOR_RESIZE 4

#endif
