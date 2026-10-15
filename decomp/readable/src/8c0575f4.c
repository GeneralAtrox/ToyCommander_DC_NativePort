#include "game.h"

/* Appends text to the report buffer. */
static void report_append(char *report, const char *text)
{
    (void)strcat(report, text);
}

/* Appends the name of an overflowing list and returns the list's size from the display configuration. */
static u32 report_list_name(char *report, s32 list)
{
    DisplayConfig *config = g_displayConfig;

    if (list == 0) {
        char name[] = {'O', 'P', 'A', 'Q', 'U', 'E', 0};

        report_append(report, name);
        return config->opaque_list_size;
    }
    if (list == 1) {
        char name[] = {'O', 'P', 'A', 'Q', 'U', 'E', ' ', 'M', 'O', 'D', 0};

        report_append(report, name);
        return config->opaque_mod_list_size;
    }
    if (list == 2) {
        char name[] = {'T', 'R', 'A', 'N', 'S', 'L', 'U', 'C', 'E', 'N', 'T', 0};

        report_append(report, name);
        return config->translucent_list_size;
    }
    if (list == 3) {
        char name[] = {'T', 'R', 'A', 'N', 'S', ' ', 'M', 'O', 'D', 0};

        report_append(report, name);
        return config->trans_mod_list_size;
    }
    if (list == 4) {
        char name[] = {'P', 'U', 'N', 'C', 'H', ' ', 'T', 'H', 'R', 'O', 'U', 'G', 'H', 0};

        report_append(report, name);
        return config->punch_list_size;
    }
    {
        char name[] = {'(', '!', '!', '!', ' ', 'B', 'A', 'D', ' ', 'L', 'I', 'S', 'T', ')', 0};

        report_append(report, name);
        return 0u;
    }
}

/* Called when a vertex list has run past its end: shows an overflow report and never returns. */
void Pvr_CheckListOverflow(u32 write_ptr, s32 list)
{
    u32 *starts = *(u32 *const *)(&g_vertexBuffer);
    DisplayConfig *config = g_displayConfig;
    char *report = g_pathResult;
    u32 limit;
    u32 capacity;
    u32 saved;
    void *capture;
    f32 max_x;
    f32 max_y;
    s32 i;

    limit = ((VB_LIST_START(&g_vertexBuffer, list) ^ PVR_ADDR_XOR) + g_listSizes[list]) - PVR_LIST_MARGIN;
    if (write_ptr <= limit) {
        return;
    }

    Gfx_SetBorderColor(write_ptr);
    Lib_GfxResetWithBgColor(0xff2020d0u);

    {
        char prefix[] = {'E', 'r', 'r', 'o', 'r', ':', ' ', 'O', 'v', 'e', 'r', 'f', 'l', 'o', 'w', ' ', 'o', 'n', ' ', 0};

        for (i = 0; i < 20; i++) {
            report[i] = prefix[i];
        }
    }

    capacity = report_list_name(report, list);
    {
        char size_label[] = {' ', 's', 'i', 'z', 'e', ' ', 0};
        char used_label[] = {' ', 'u', 's', 'e', 'd', ' ', 0};
        char end_label[] = {' ', 'b', 'y', 't', 'e', 's', 0};

        report_append(report, size_label);
        report_append(report, Text_FormatInt((s32)g_listSizes[list]));
        report_append(report, used_label);
        report_append(report, Text_FormatInt((s32)capacity));
        report_append(report, end_label);
    }

    capture = Mem_AllocAligned32(SCREEN_CAPTURE_BYTES);
    if (capture == 0) {
        char failed[] = {'(', 'C', 'a', 'n', 'n', 'o', 't', ' ', 'c', 'a', 'p', 't', 'u', 'r', 'e', ')', 0};

        report_append(report, failed);
    } else {
        max_x = g_screenWidth - 1.0f;
        max_y = g_screenHeight - 1.0f;
        sh4_set_fr(0, 0.0f);
        sh4_set_fr(1, 0.0f);
        sh4_set_fr(2, max_x);
        sh4_set_fr(3, max_y);
        (void)Screen_CaptureRgb(capture);

        {
            char shot[] = {'(', 'S', 'c', 'r', 'e', 'e', 'n', 's', 'h', 'o', 't', ' ', 0};
            char at[] = {'a', 't', ' ', 'a', ' ', 0};
            char pattern[] = {'%', 's', '%', '0', 0};

            report_append(report, shot);
            report_append(report, at);
            /* sprintf takes more arguments than its prototype shows: call it as the variadic function it is. */
            (void)((s32 (*)(char *, const char *, ...))sprintf)(report, at, pattern, report,
                                                                (u32)(uintptr_t)capture, SCREEN_CAPTURE_BYTES);
        }
    }

    /* Copy the list start addresses into the list pointers (the TA address form). */
    g_listPtrs.opaque = starts[0] ^ PVR_ADDR_XOR;
    g_listPtrs.translucent = starts[2] ^ PVR_ADDR_XOR;
    g_listPtrs.punch_through = starts[4] ^ PVR_ADDR_XOR;
    if (config->opaque_mod_list_size != 0) {
        g_listPtrs.opaque_mod = starts[1] ^ PVR_ADDR_XOR;
    }
    if (config->trans_mod_list_size != 0) {
        g_listPtrs.trans_mod = starts[3] ^ PVR_ADDR_XOR;
    }

    saved = g_listPtrs.opaque;
    g_curListPtr = &g_listPtrs.opaque;
    Pvr_SetClipRect(0, 0, 639, 479);
    *g_curListPtr = saved;

    starts[2] = (starts[2] & 0xfc000000u) | (g_listPtrs.translucent & 0x03ffffffu);
    starts[0] = (starts[0] & 0xfc000000u) | (g_listPtrs.opaque & 0x03ffffffu);
    starts[4] = (starts[4] & 0xfc000000u) | (g_listPtrs.punch_through & 0x03ffffffu);
    if (config->opaque_mod_list_size != 0) {
        starts[1] = (starts[1] & 0xfc000000u) | (g_listPtrs.opaque_mod & 0x03ffffffu);
    }
    if (config->trans_mod_list_size != 0) {
        starts[3] = (starts[3] & 0xfc000000u) | (g_listPtrs.trans_mod & 0x03ffffffu);
    }

    (void)kmEndPass(&g_vertexBuffer);
    (void)kmRender(1u);
    (void)Km_WaitVSync();
    (void)kmEndScene(&g_kmConfig);
    g_inPass = 0;

    do {
        (void)App_Idle();
    } while (Lib_InputAnyButtonPressed(0xffffffffu) != 0u);

    for (;;) {
        (void)Debug_Alert(g_errorStream, report, 0u, 0);
    }
}
