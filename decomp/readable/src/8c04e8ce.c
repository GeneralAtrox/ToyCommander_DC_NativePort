#include "game.h"

/* Sets the interrupt mask bits (SR.I3..I0) to imask, keeping T and clearing M, Q and S. */
static void Sys_SetInterruptMask(u32 imask)
{
    u32 t = sh4_t();
    u32 sr = (sh4_stc_sr() & 0xfffffcfcu) | t;

    sr = (sr & 0xffffff0fu) | imask;
    sh4_ldc_sr(sr);
    sh4_set_t(t);
}

/* Boot-time system init: config, hardware, heap, peripherals, then the app-level inits. */
void Sys_Init(const char *name)
{
    u8 *sys_config = (u8 *)&g_sysConfigFlags;
    u8 *error_stream = (u8 *)&g_errorStream;
    u8 *ret_fn = (u8 *)&g_returnToMenuFn;
    u32 mem_word;
    u32 heap_base;
    u32 heap_size;

    Sy_CfgInit((void *)(sys_config + 0x18044));
    Sys_ReadConfig();

    Sys_SetInterruptMask(0xf0u);
    g_returnToMenuFn = (SdkProc)(ret_fn - 0x24e74);
    syHwInit();

    mem_word = *(u32 *)(ret_fn - 0x1a590);
    heap_base = (mem_word | 0x80000000u) & 0xffffffe0u;
    heap_size = ((mem_word & 0xe0000000u) | 0x0d000000u) - heap_base - 32u;
    syMallocInit((void *)(uintptr_t)(heap_base + 32u), heap_size);

    Display_InitHardware();
    syHwInit2();
    pdInitPeripheral(0, sys_config + 4, sys_config + 0xc024);
    syRtcInit();

    Sys_SetInterruptMask(0u);
    Fs_Init();
    g_appFramesOn = 1u;
    Shc_StrCpyUnaligned((char *)error_stream + 4, name, 0u);
    Clock_Init();
    Random_SeedFromRtc();
}
