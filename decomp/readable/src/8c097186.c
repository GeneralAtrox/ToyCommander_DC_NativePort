#include "game.h"

/*
 * Buffered stream read: reads `size` bytes from the open file `param_1` into
 * `param_2` (or skips them when param_2 is NULL). Bytes left in the sector
 * buffer are used first, whole sectors are read straight into the
 * destination, and a trailing partial sector goes through the sector buffer.
 * A pending skip is consumed first. Returns the bytes read, or the error
 * code if nothing was read.
 */
s32 fn_8c097186(u32 param_1, u32 param_2, s32 param_3)
{
    GDFS gdfs = (GDFS)(uintptr_t)param_1;
    u8 *dst = (u8 *)(uintptr_t)param_2;
    s32 remaining = param_3;
    u32 total = 0u;
    u32 *pendingSkip = (u32 *)(g_libGripIconPvr + 0x274);
    u32 *sectorBuf = (u32 *)(g_libGripIconPvr + 0x270);
    u32 *bufFill = (u32 *)((u8 *)&g_screenReadPixelFn + 0xd64);
    u32 *bufPos = (u32 *)((u8 *)&g_screenReadPixelFn + 0xd68);
    u32 skip;
    u32 chunk;
    s32 result;

    skip = *pendingSkip;
    if (skip != 0u) {
        *pendingSkip = 0u;
        (void)fn_8c097186(param_1, 0u, (s32)skip);
    }

    if (remaining == 0) {
        return 0;
    }

    /* Use what is still buffered. */
    chunk = *bufFill - *bufPos;
    if (chunk != 0u) {
        u32 pos = *bufPos;
        if ((s32)chunk >= remaining) {
            chunk = (u32)remaining;
        }
        if (dst != NULL) {
            Sdk_MemCpyDuck(dst, (u8 *)(uintptr_t)(pos + *sectorBuf), chunk);
            dst += chunk;
        }
        remaining -= (s32)chunk;
        total = chunk;
        *bufPos += chunk;
    }

    /* Whole sectors directly into the destination. */
    if (remaining >= FS_SECTOR_SIZE && ((u32)(uintptr_t)dst & 3u) == 0u) {
        s32 sectors = remaining >> 11;
        u32 bytes = (u32)sectors << 11;
        if (dst == NULL) {
            (void)gdFsSeek(gdfs, sectors, 1);
        } else {
            u32 misaligned = (u32)(uintptr_t)dst & 0x1fu;
            if (misaligned != 0u) {
                syCacheOCWB(dst, 1u);
            }
            syCacheOCI(dst, bytes);
            if (misaligned != 0u) {
                result = gdFsRead(gdfs, sectors, dst);
                if (result >= 0) {
                    result = sectors;
                }
            } else {
                do {
                    result = gdFsReqRd32(gdfs, sectors, dst);
                } while (result == 0);
            }
            if (result < 0) {
                if ((s32)total > 0) {
                    return (s32)total;
                }
                return result;
            }
            bytes = (u32)result << 11;
            dst += bytes;
        }
        remaining -= (s32)bytes;
        total += bytes;
    }

    /* The tail goes through the sector buffer. */
    if (remaining > 0) {
        syCacheOCI((void *)(uintptr_t)*sectorBuf, FS_SECTOR_SIZE);
        (void)Lib_MovieDrainStream(gdfs, 1);
        do {
            result = gdFsRead(gdfs, 1, (void *)(uintptr_t)*sectorBuf);
            if (result < 0) {
                *bufPos = 0u;
                *bufFill = 0u;
                if ((s32)total > 0) {
                    return (s32)total;
                }
                return result;
            }
            *bufFill = FS_SECTOR_SIZE;
            if (FS_SECTOR_SIZE >= remaining) {
                chunk = (u32)remaining;
            } else {
                chunk = *bufFill;
            }
            if (dst != NULL) {
                Sdk_MemCpyDuck(dst, (void *)(uintptr_t)*sectorBuf, chunk);
                dst += chunk;
            }
            remaining -= (s32)chunk;
            *bufPos = chunk;
            total += chunk;
        } while (remaining > 0);
    }

    return (s32)total;
}
