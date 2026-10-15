/* The port's replacements for the game-range hardware functions (decomp/HARDWARE_FUNCTIONS.md). The memory helpers
 * do their job; the device and system ones log their first call like every other stub (the platform layer replaces
 * them later). The program entry (8c010000) and the DBR read (8c04f0c8) are not needed: main.c starts Game_Main. */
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

void Sys_Init(const char *name)
{
    (void)name;
    port_stub(0x8c04e8ceu, "Sys_Init");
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

void Display_InitHardware(void) { port_stub(0x8c056bb8u, "Display_InitHardware"); }

s32 Pvr_SetDisplayMode(s32 unused_width, s32 unused_height, s32 unused_bpp)
{
    (void)unused_width;
    (void)unused_height;
    (void)unused_bpp;
    port_stub(0x8c056e60u, "Pvr_SetDisplayMode");
    return 0;
}

void Cache_WriteBack(const void *addr, u32 size)
{
    (void)addr;
    (void)size;
}
