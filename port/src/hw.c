/* Toy Commander's replacements for its game-range hardware functions (decomp/HARDWARE_FUNCTIONS.md; game.json
 * "hardware" lists them). The memory helpers do their job; start-up runs the original's init order; the sound ones
 * run the original's steps on the kit's Audio64 layer (sdk/am_sys.c, sdk/ac_digi.c), its copy into the sound RAM a
 * plain one; the engine's vertex repeat (8c075850) copies in guest RAM. The two display functions are in
 * display_hw.c. The program entry
 * (8c010000) and the DBR read (8c04f0c8) are not needed: the kit's main.c starts Game_Main (game.json "entry"). */
#include "game.h"
#include "port_stub.h"

void port_exit(const char *why, int code); /* main.c: report, then exit */

/* The copy into the sound RAM (8c049e1c): whole 32-bit words, size >> 2 of them; the G2 FIFO wait is the console's. */
void SoundRam_Write(void *dst, const void *src, s32 size)
{
    if (size >> 2 > 0) memmove(dst, src, (u32)(size >> 2) * 4u);
}

/* The sound start-up (8c04a0f2): the callbacks, the Audio64 driver loaded through the file callback, the driver's
 * port table address read from the sound RAM (a word the driver sets; read until it holds still), every port
 * stopped, then the game's sound server, the CD input and the channel tables. TRUE (1), or FALSE (0) if a step
 * fails. The two interrupt-chain functions are guest code the kit's AC layer never calls. */
#define SND_DRIVER_TABLE_WORD 0xa08000e8u /* ac.h AC_PORT_CURRENT_READ_ADDRESS's word in the driver */
#define SND_DRIVER_TABLE 0x8c0d9064u      /* where the game keeps the table's SH-4 address (written only) */
#define SND_RAM_BASE 0xa0800000u
#define SND_INT_EVENT_ID 0x0b20u
#define SND_CHAIN_ADD 0x8c0b399cu
#define SND_CHAIN_DELETE 0x8c0b3ca4u
#define SND_DRIVER_AUDIO64 1

s32 Sound_InitDriver(void)
{
    volatile u32 *table_word = (volatile u32 *)(uintptr_t)SND_DRIVER_TABLE_WORD;
    u32 *table = (u32 *)(uintptr_t)SND_DRIVER_TABLE, size = 0, v;
    if (g_soundReady) return 1;
    Am_SetMemoryCallbacks((SdkProc)Sound_AllocCallback, (SdkProc)Sound_FreeCallback);
    Am_SetFileCallback((SdkProc)File_IoCallback);
    Ac_SetIntEventId(SND_INT_EVENT_ID);
    Ac_SetChainAddFunc((SdkProc)(uintptr_t)SND_CHAIN_ADD);
    Ac_SetChainDeleteFunc((SdkProc)(uintptr_t)SND_CHAIN_DELETE);
    Ac_SetIntCallback(Sound_NopCallback);
    if (!amSelectDriver(SND_DRIVER_AUDIO64)) return 0;
    if (!amFileGetSize(Am_GetDriverFileName(), &size)) return 0;
    void *buf = syMalloc(size);
    if (!buf) return 0;
    if (!amInit(buf, size)) return 0;
    syFree(buf);
    do {
        v = *table_word;
        *table = v;
    } while (*table_word != v);
    *table = v + SND_RAM_BASE;
    while (!acDigiMultiStop(0xffffffffu, 0xffffffffu)) {
    }
    Sound_ServerCallback();
    acCdInit();
    SoundChan_InitTables();
    g_soundReady = 1;
    return 1;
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

s32 Sys_Shutdown(s32 force)
{
    (void)force;
    port_stub(0x8c04e9e0u, "Sys_Shutdown");
    port_exit("Sys_Shutdown", 0);
    return 0;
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
