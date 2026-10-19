#include "game.h"

/* Opens a 0x1114-byte stream object (allocated when obj is NULL): attaches the source, probes it, sets it up
 * with the given width/height (defaulting to the source's own), installs its method table and returns it.
 * Returns 0 (freeing the object) on failure. */
s32 fn_8c09c524(s32 param_1, s32 param_2, s32 param_3, s32 param_4)
{
    u8 *obj = (u8 *)(uintptr_t)(u32)param_1;
    s32 source = param_2;
    s32 width = param_3;
    s32 height = param_4;

    if (obj == NULL) {
        obj = (u8 *)Mem_Calloc(1, 0x1114, 0u);
    }
    if (obj == NULL) {
        return 0;
    }

    if (source != 0) {
        *(s32 *)(obj + 0x1044) = source;
        if (fn_8c09b3fe((s32)(uintptr_t)obj) != 0) {
            if (fn_8c09c114((s32)(uintptr_t)obj) != 0) {
                Mem_Free(obj);
                return 0;
            }
            if (fn_8c09b3fe((s32)(uintptr_t)obj) != 0) {
                Mem_Free(obj);
                return 0;
            }
        }

        if (height < 1) {
            s16 source_height = *(s16 *)(obj + 0x16);
            height = source_height;
            *(s16 *)(obj + 0x0e) = source_height;
        }
        if (width < 1) {
            s16 source_width = *(s16 *)(obj + 0x14);
            width = source_width;
            *(s16 *)(obj + 0x0c) = source_width;
        }
    }

    if (fn_8c09c416((s32)(uintptr_t)obj, width, (u32)height) == 0) {
        Mem_Free(obj);
        return 0;
    }

    /* method table */
    *(u32 *)(obj + 0x34) = (u32)(uintptr_t)fn_8c09c38c;
    *(u32 *)(obj + 0x2c) = (u32)(uintptr_t)fn_8c09c4e4;
    *(u32 *)(obj + 0x24) = (u32)(uintptr_t)fn_8c09c4c6;
    *(u32 *)(obj + 0x28) = (u32)(uintptr_t)fn_8c09c524;
    *(u32 *)(obj + 0x4c) = (u32)(uintptr_t)fn_8c09c336;
    *(u32 *)(obj + 0x3c) = (u32)(uintptr_t)fn_8c09c508;
    *(u32 *)(obj + 0x1094) = 4;
    *(u32 *)(obj + 0x1090) = 4;
    return (s32)(uintptr_t)obj;
}
