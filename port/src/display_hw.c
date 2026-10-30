/* Toy Commander's platform layer: the two display hardware functions (decomp/HARDWARE_FUNCTIONS.md), written from the original's
 * disassembly. They keep its order and every write the game reads back, and they drop the PowerVR device work:
 *   - Display_InitHardware (8c056bb8): default size, frame-buffer height, cable and Kamui mode code, then the Kamui
 *     device and mode calls (the kit's sdk/kamui2_misc.c) and the border colour. The store-queue address registers
 *     are not written.
 *   - Pvr_SetDisplayMode (8c056e60): the first call sizes Kamui's configuration and vertex lists (g_kmConfig,
 *     g_listSizes), allocates the vertex buffer and Kamui's work area, then sets the screen size, clip, mouse area,
 *     PVR headers, fonts and cursor, and returns 1. Kamui's system configuration call (8c06cd34) is the kit's
 *     kmSetSystemConfiguration (sdk/kamui2_scene.c), and kmSetCheapShadowMode (8c06cadc) sets the modifier volumes'
 *     shadow intensity, half. Left out: the Kamui calls 8c06caac and 8c06cb34 (the kit's Kamui module needs no such
 *     set-up), the 0x005f80d8 register write, and the sums of Kamui-reported sizes into 0x8c0fc444. Later calls redo
 *     only the size, clip, fonts and cursor. */
#include "game.h"
#include "platform.h"
#include "kamui2.h"

#define DISPLAY_CFG_TV_ONLY 0x00008000u   /* refuse a cable whose broadcast is 0x10000 */
#define DISPLAY_CFG_NEEDS_0x10000 0x00010000u
#define DISPLAY_CFG_FONT 0x00002000u      /* load the 8x8 font sheet */
#define DISPLAY_CFG_CURSOR 0x00001000u    /* load the mouse cursor texture */
#define DISPLAY_CFG_WAIT_VSYNC 0x00000800u /* one more vsync wait after set-up */
#define SYSCFG_CABLE_MASK 0x001f0000u
#define SYSCFG_BROADCAST_0 0x00010000u
#define KM_MODE_VGA 0x31u
#define KM_CONFIG_FLAGS 0x00100001u
#define KM_CONFIG_FLAG_WAIT 0x20u
#define KM_FRAME_BUFFERS_MAX 3u
#define KM_UNSET 0xffffffffu
#define KM_SHADOW_INTENSITY 0x80 /* modifier volumes scale shadow polygons by 128/256 */
#define KM_UNCACHED(p) (((u32)(uintptr_t)(p) & 0x3fffffffu) | 0xa0000000u)
/* g_kmConfig words in its undeclared bytes 0x10..0x23 */
#define KM_CFG_WORD(off) (*(u32 *)((u8 *)&g_kmConfig + (off)))
#define KM_CFG_TEXTURE_MEMORY 0x14
#define KM_CFG_TEXTURE_COUNT 0x18
#define KM_CFG_PALETTE_COUNT 0x1c
#define KM_CFG_WORK 0x20
#define PERCENT 100.0f
/* The font and cursor texture names sit in guest data, in the bytes the names list as g_libCursorPvr. */
#define FONT_TEXTURE_NAME ((const char *)(uintptr_t)0x8c0a8bfcu)
#define CURSOR_TEXTURE_NAME ((const char *)(uintptr_t)0x8c0a89e8u)

void Display_InitHardware(void)
{
    DisplayConfig *config = g_displayConfig;
    u32 cable;
    u32 bpp_code;

    if (config->width == 0) config->width = DISPLAY_DEFAULT_WIDTH;
    if (config->height == 0) config->height = DISPLAY_DEFAULT_HEIGHT;
    g_frameBufferHeight = (f32)config->height;
    g_frameBufferYScale = 1.0f;
    cable = g_sysConfigFlags & SYSCFG_CABLE_MASK;
    if (cable == SYSCFG_VGA) {
        g_videoCable = 1;
        g_displayModeCode = KM_MODE_VGA;
    } else {
        if (config->flags & DISPLAY_CFG_TV_ONLY) {
            if (cable == SYSCFG_BROADCAST_0) App_Exit(0);
            g_videoCable = 2;
        } else if (config->flags & DISPLAY_CFG_NEEDS_0x10000) {
            if (cable != SYSCFG_BROADCAST_0) App_Exit(0);
            g_videoCable = 0;
        } else {
            g_videoCable = cable == SYSCFG_BROADCAST_0 ? 0 : 2;
        }
        g_displayModeCode =
            Display_FindModeCode(config->width, config->height, (s32)(config->flags & DISPLAY_CFG_ALT_MODE));
    }
    Km_InitDevice(0);
    Km_SetCallback11((KmCallbackFunc)Display_SelectLines);
    switch (config->bpp) {
    case 15: bpp_code = 1; break;
    case 24: bpp_code = 4; break;
    case 32: bpp_code = 5; break;
    default: bpp_code = 0; break;
    }
    kmSetDisplayMode(g_displayModeCode, bpp_code, config->flags & DISPLAY_CFG_KM_ARG3,
                     config->flags & DISPLAY_CFG_KM_ARG4);
    Gfx_SetBorderColor(config->border_color);
}

/* A list's share of the vertex bank: 32 bytes per configured unit plus 0x50, none when the list is off. */
static u32 list_bytes(u32 units) { return units ? units * 32u + 0x50u : 0u; }

static f32 list_percent(u32 units, u32 bank) { return (f32)list_bytes(units) / (f32)bank * PERCENT; }

/* Sizes g_kmConfig and the five vertex lists, then allocates the vertex banks and Kamui's work area.
 * Returns 0 when an allocation fails (the original then returns 0 from Pvr_SetDisplayMode). */
static int setup_vertex_buffer(const DisplayConfig *config)
{
    KMSYSTEMCONFIGSTRUCT *km = &g_kmConfig;
    KmPassInfo *pass = &km->passes[0];
    u32 bank;
    void *buffer;
    void *work;

    km->flags = KM_CONFIG_FLAGS;
    if (config->flags & DISPLAY_CFG_WAIT_VSYNC) km->flags |= KM_CONFIG_FLAG_WAIT;
    km->frame_buffer_count = config->value_14 > KM_FRAME_BUFFERS_MAX ? KM_FRAME_BUFFERS_MAX : config->value_14;
    km->vertex_bank_count = (u32)config->replay_frames;
    if (config->value_40 != KM_UNSET) KM_CFG_WORD(KM_CFG_TEXTURE_COUNT) = config->value_40;
    if (config->value_44 != KM_UNSET) KM_CFG_WORD(KM_CFG_PALETTE_COUNT) = config->value_44;
    KM_CFG_WORD(KM_CFG_TEXTURE_MEMORY) = config->value_3c & ~31u;
    g_listSizes[PVR_PASS_LIST_OPAQUE] = list_bytes(config->opaque_list_size);
    g_listSizes[PVR_PASS_LIST_OPAQUE_MOD] = list_bytes(config->opaque_mod_list_size);
    g_listSizes[PVR_PASS_LIST_TRANSLUCENT] = list_bytes(config->translucent_list_size);
    g_listSizes[PVR_PASS_LIST_TRANS_MOD] = list_bytes(config->trans_mod_list_size);
    g_listSizes[PVR_PASS_LIST_PUNCH] = list_bytes(config->punch_list_size);
    bank = (g_listSizes[0] + g_listSizes[1] + g_listSizes[2] + g_listSizes[3] + g_listSizes[4] + 31u) & ~31u;
    km->vertex_buffer_size = bank;
    pass->list_buffer_pct[PVR_PASS_LIST_OPAQUE] = list_percent(config->opaque_list_size, bank);
    pass->list_buffer_pct[PVR_PASS_LIST_OPAQUE_MOD] = list_percent(config->opaque_mod_list_size, bank);
    pass->list_buffer_pct[PVR_PASS_LIST_TRANSLUCENT] = list_percent(config->translucent_list_size, bank);
    pass->list_buffer_pct[PVR_PASS_LIST_TRANS_MOD] = list_percent(config->trans_mod_list_size, bank);
    pass->list_buffer_pct[PVR_PASS_LIST_PUNCH] = list_percent(config->punch_list_size, bank);
    km->vertex_buffer_size = bank * km->vertex_bank_count;

    /* Kamui's begin-scene argument: pointers to the frame-buffer state. */
    *(u32 *)(uintptr_t)0x8c0fcea4u = 0x8c0fce40u;
    *(u32 *)(uintptr_t)0x8c0fcea8u = 0x8c0fce20u;
    *(u32 *)(uintptr_t)0x8c0fceacu = 0x8c0fce84u;
    buffer = Mem_AllocAligned(km->vertex_buffer_size);
    km->vertex_buffer = (void *)(uintptr_t)KM_UNCACHED(buffer);
    work = Mem_AllocAligned32((KM_CFG_WORD(KM_CFG_TEXTURE_COUNT) * 24u + KM_CFG_WORD(KM_CFG_PALETTE_COUNT) * 0x4cu) *
                              4u);
    KM_CFG_WORD(KM_CFG_WORK) = (u32)(uintptr_t)work;
    if (work == NULL) {
        Mem_FreeAligned(km->vertex_buffer);
        km->vertex_buffer = NULL;
        return 0;
    }
    port_log("display: vertex buffer %08x, %u banks of %u bytes\n", (u32)(uintptr_t)buffer, km->vertex_bank_count,
             bank);
    return kmSetSystemConfiguration(km) == 0;
}

static void load_font_and_cursor(const DisplayConfig *config)
{
    g_texImageInMemory = 1;
    if (config->flags & DISPLAY_CFG_FONT) Font_Load(FONT_TEXTURE_NAME, NULL, 8.0f, 8.0f);
    if (config->flags & DISPLAY_CFG_CURSOR) StripHead_LoadTexture(CURSOR_TEXTURE_NAME, NULL);
    g_texImageInMemory = 0;
}

s32 Pvr_SetDisplayMode(s32 unused_width, s32 unused_height, s32 unused_bpp)
{
    DisplayConfig *config = g_displayConfig;
    (void)unused_width;
    (void)unused_height;
    (void)unused_bpp;

    g_displayFullScreen = 1;
    if (g_displayReady) { /* a mode change after start-up */
        StripHead_BlockGlobalParams(0);
        g_screenWidth = (f32)config->width;
        g_screenHeight = (f32)config->height;
        g_clipMinX = 0.0f;
        g_clipMinY = 0.0f;
        g_clipMaxX = g_screenWidth - 1.0f;
        g_clipMaxY = g_screenHeight - 1.0f;
        g_clipRectFn(sh4_ftrc(g_clipMinX), sh4_ftrc(g_clipMinY), sh4_ftrc(g_clipMaxX), sh4_ftrc(g_clipMaxY));
        TexturePool_End();
        load_font_and_cursor(config);
        return 1;
    }

    if (!setup_vertex_buffer(config)) return 0;
    Gfx_SetVsyncInterval((s32)config->value_1c);
    g_screenWidth = (f32)config->width;
    g_screenHeight = (f32)config->height;
    Km_SetClipRect(0, 0, (u32)sh4_ftrc(g_screenWidth - 1.0f), (u32)sh4_ftrc(g_screenHeight - 1.0f));
    g_mouseLastX = (f32)config->width * 0.5f;
    g_mouseLastY = (f32)config->height * 0.5f;
    Mouse_SetRect(0.0f, 0.0f, g_screenWidth - 1.0f, g_screenHeight - 1.0f);
    kmSetCheapShadowMode(KM_SHADOW_INTENSITY);
    StripHead_BlockGlobalParams(0);
    g_inPass = 0;
    PvrHeaders_InitAll();
    Lib_GfxResetWithBgColor(config->fog_color);
    if (config->flags & DISPLAY_CFG_WAIT_VSYNC) Km_WaitVSync();
    Km_WaitVSync();
    g_mouseCursorOn = 1;
    load_font_and_cursor(config);
    g_displayReady = 1;
    return 1;
}

/* Lib_ScreenReadPixel (8c0923e0, a hardware read): the original asks Kamui for the frame buffer surface, takes one of
 * the two frame buffer addresses (g_frameBuffer0Addr / g_frameBuffer1Addr: the one the surface is not), adds the pixel's
 * index (u32 row * pitch, to f32, plus x, back to u32) as 16-bit words, reads that word from the video memory mirror
 * at 0xa5000000 and widens the RGB565 word to ARGB (low bits zero, alpha 0xff). The kit has no video memory image of
 * the frame buffer, so the word comes from gfx_read_pixel (the displayed 640x480 frame); the buffer address is not
 * needed. The kit's surface gives pitch 640. A pixel off the screen reads as black, as video memory zeroes would.
 * Nothing in the game reads its hook (g_screenReadPixelFn, installed by Lib_GfxInstallHooks), see the notes. */
#define SURFACE_WORD_PITCH 3 /* KMSURFACEDESC: width (the row pitch in pixels) is its fourth word */
static u32 f32_to_u32(f32 v)
{
    return v > 2147483648.0f ? (u32)(s32)(v - 4294967296.0f) : (u32)(s32)v; /* the compiler's unsigned conversion */
}

u32 Lib_ScreenReadPixel(f32 x, f32 y)
{
    u32 surface[8] = {0};
    u16 word = 0;
    u32 pitch, index;
    Km_GetFrameBufferSurface((KMSURFACEDESC *)surface);
    pitch = surface[SURFACE_WORD_PITCH];
    index = f32_to_u32((f32)(f32_to_u32(y) * pitch) + x);
    if (pitch) gfx_read_pixel(index % pitch, index / pitch, &word);
    return 0xff000000u | ((u32)(word >> 8 & 0xf8u) << 16) | ((u32)(word >> 3 & 0xfcu) << 8) | ((u32)(word << 3 & 0xf8u));
}
