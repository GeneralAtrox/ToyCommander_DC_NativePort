/* Guest RAM: one 16 MB shared section mapped at 0x8c000000 and again at its 0x0c000000 mirror, so a guest pointer
 * is a host pointer (this is a 32-bit, large-address-aware process). The views are read/write but not executable:
 * a call to a guest code address faults and dispatch.c sends it to the host function. */
#include <string.h>
#include <windows.h>
#include "port.h"

int guest_mem_init(void)
{
    HANDLE sec = CreateFileMappingW(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, GUEST_RAM_SIZE, NULL);
    void *ram = (void *)(uintptr_t)GUEST_RAM_BASE, *mirror = (void *)(uintptr_t)GUEST_MIRROR_BASE;
    if (!sec) {
        port_log("guest RAM: CreateFileMapping failed (%lu)\n", GetLastError());
        return 0;
    }
    if (MapViewOfFileEx(sec, FILE_MAP_ALL_ACCESS, 0, 0, GUEST_RAM_SIZE, ram) != ram) {
        port_log("guest RAM: cannot map at %08x (%lu)\n", GUEST_RAM_BASE, GetLastError());
        return 0;
    }
    if (MapViewOfFileEx(sec, FILE_MAP_ALL_ACCESS, 0, 0, GUEST_RAM_SIZE, mirror) != mirror) {
        port_log("guest RAM: cannot map the mirror at %08x (%lu)\n", GUEST_MIRROR_BASE, GetLastError());
        return 0;
    }
    /* Just past RAM: reserved, so a run off the end faults instead of touching host memory. */
    VirtualAlloc((void *)(uintptr_t)(GUEST_RAM_BASE + GUEST_RAM_SIZE), 0x10000, MEM_RESERVE, PAGE_NOACCESS);
    VirtualAlloc((void *)(uintptr_t)(GUEST_MIRROR_BASE + GUEST_RAM_SIZE), 0x10000, MEM_RESERVE, PAGE_NOACCESS);
    port_log("guest RAM: 16 MB at %08x, mirror at %08x\n", GUEST_RAM_BASE, GUEST_MIRROR_BASE);
    return 1;
}

int guest_is_ram(u32 addr)
{
    return (addr - GUEST_RAM_BASE) < GUEST_RAM_SIZE || (addr - GUEST_MIRROR_BASE) < GUEST_RAM_SIZE;
}

u32 guest_fold(u32 addr)
{
    return (addr - GUEST_MIRROR_BASE) < GUEST_RAM_SIZE ? addr - GUEST_MIRROR_BASE + GUEST_RAM_BASE : addr;
}

int guest_load(u32 addr, const u8 *data, u32 size)
{
    addr = guest_fold(addr);
    if (addr < GUEST_RAM_BASE || size > GUEST_RAM_SIZE || addr - GUEST_RAM_BASE > GUEST_RAM_SIZE - size) return 0;
    memcpy((void *)(uintptr_t)addr, data, size);
    return 1;
}
