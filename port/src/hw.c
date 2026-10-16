/* Toy Commander's replacements for its game-range hardware functions (decomp/HARDWARE_FUNCTIONS.md; game.json
 * "hardware" lists them). The memory helpers do their job; start-up runs the original's init order; the sound ones
 * log their first call like every other stub; the engine's vertex repeat (8c075850) copies in guest RAM. The two
 * display functions are in display_hw.c. The program entry
 * (8c010000) and the DBR read (8c04f0c8) are not needed: the kit's main.c starts Game_Main (game.json "entry"). */
#include "game.h"
#include "port_stub.h"

void port_exit(const char *why, int code); /* main.c: report, then exit */

void SoundRam_Write(void *dst, const void *src, s32 size)
{
    (void)dst;
    (void)src;
    (void)size;
    port_stub(0x8c049e1cu, "SoundRam_Write");
}

s32 Sound_InitDriver(void)
{
    port_stub(0x8c04a0f2u, "Sound_InitDriver");
    return 0;
}

/* The original start-up's order (8c04e8ce, read from the boot file): system config, the game's config, the
 * return-to-menu handler, hardware, heap, display, peripherals, RTC, file system, then the running flag, the
 * application name, the clock and the random seed. Interrupt masking has no host counterpart. */
#define SYS_CFG_WORK 0x8c0f80bcu
#define SYS_RETURN_TO_MENU 0x8c0bade0u /* guest code: reached through the dispatcher if ever called */
#define SYS_BSS_END_WORD 0x8c0c56c4u   /* the linker's end-of-BSS address, a word in the boot file */
#define SYS_RAM_END 0x8d000000u
#define SYS_PAD_RECV 0x8c0e007cu
#define SYS_PAD_SEND 0x8c0ec09cu
#define SYS_APP_NAME 0x8c0dfc78u

void Sys_Init(const char *name)
{
    u32 heap = (*(u32 *)(uintptr_t)SYS_BSS_END_WORD | 0x80000000u) & ~31u;
    Sy_CfgInit((void *)(uintptr_t)SYS_CFG_WORK);
    Sys_ReadConfig();
    g_returnToMenuFn = (SdkProc)(uintptr_t)SYS_RETURN_TO_MENU;
    syHwInit();
    syMallocInit((void *)(uintptr_t)(heap + 32u), SYS_RAM_END - heap - 32u);
    Display_InitHardware();
    syHwInit2();
    pdInitPeripheral(0, (void *)(uintptr_t)SYS_PAD_RECV, (void *)(uintptr_t)SYS_PAD_SEND);
    syRtcInit();
    Fs_Init();
    g_appFramesOn = 1;
    for (char *dst = (char *)(uintptr_t)SYS_APP_NAME; (*dst++ = *name++) != 0;) {
    }
    Clock_Init();
    Random_SeedFromRtc();
}

void Sys_Shutdown(s32 force)
{
    (void)force;
    port_stub(0x8c04e9e0u, "Sys_Shutdown");
    port_exit("Sys_Shutdown", 0);
}

void *Mem_Fill(void *dst, s32 value, u32 size) { return memset(dst, value & 0xff, size); }

void *Mem_Zero(void *dst, u32 size) { return memset(dst, 0, size); }

void *Mem_Copy(void *dst, const void *src, u32 size) { return memmove(dst, src, size); }

void *Mem_CopyBlocks32(void *dst, const void *src, u32 block_count) { return memmove(dst, src, block_count * 32u); }

void Cache_WriteBack(const void *addr, u32 size)
{
    (void)addr;
    (void)size;
}

/* Repeats a strip vertex in the 64-byte vertex stream at r14 (the store-queue address the vertex list is written
 * through): copies the 64 bytes at r14 - 0x80, read back through the cached RAM address (^ 0x6c000000), to r14 and
 * advances r14 by 0x40. The original's cache invalidate and store-queue flushes have no host counterpart. */
#define VTX_READBACK_XOR 0x6c000000u
#define VTX_BYTES 0x40u

void Lib_VtxRepeatPrevTex(void)
{
    u32 at = sh4_r(14);
    memmove((void *)(uintptr_t)at, (const void *)(uintptr_t)((at - 2u * VTX_BYTES) ^ VTX_READBACK_XOR), VTX_BYTES);
    sh4_set_r(14, at + VTX_BYTES);
}
