#include "game.h"

/* Opens a 0x1114-byte stream object (allocated when obj is NULL): attaches the source, probes it, sets it up
 * with the given width/height (defaulting to the source's own), installs its method table and returns it.
 * Returns 0 (freeing the object) on failure. */
void *Movie_OpenStream(void *stream, u32 source, s32 width, s32 height)
{
    s32 param_1 = (s32)(uintptr_t)stream;
    s32 param_2 = source;
    u8 *obj = (u8 *)(uintptr_t)(u32)param_1;
    s32 source_local = param_2;

    if (obj == NULL) {
        obj = (u8 *)Mem_Calloc(1, 0x1114, 0u);
    }
    if (obj == NULL) {
        return (void *)(uintptr_t)0;
    }

    if (source_local != 0) {
        *(s32 *)(obj + 0x1044) = source_local;
        if (Lib_MovieReadHeader((void *)(uintptr_t)((s32)(uintptr_t)obj)) != 0) {
            if (Stream_InitContext((void *)(uintptr_t)((s32)(uintptr_t)obj)) != 0) {
                Mem_Free(obj);
                return (void *)(uintptr_t)0;
            }
            if (Lib_MovieReadHeader((void *)(uintptr_t)((s32)(uintptr_t)obj)) != 0) {
                Mem_Free(obj);
                return (void *)(uintptr_t)0;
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

    if (Gfx_ReallocBuffer((void *)(uintptr_t)((s32)(uintptr_t)obj), width, (u32)height) == 0) {
        Mem_Free(obj);
        return (void *)(uintptr_t)0;
    }

    /* method table */
    *(u32 *)(obj + 0x34) = (u32)(uintptr_t)Obj_UpdateState;
    *(u32 *)(obj + 0x2c) = (u32)(uintptr_t)Obj_Destroy;
    *(u32 *)(obj + 0x24) = (u32)(uintptr_t)Obj_SetValue;
    *(u32 *)(obj + 0x28) = (u32)(uintptr_t)Movie_OpenStream;
    *(u32 *)(obj + 0x4c) = (u32)(uintptr_t)Gfx_GetCurrentRow;
    *(u32 *)(obj + 0x3c) = (u32)(uintptr_t)Obj_GetKind;
    *(u32 *)(obj + 0x1094) = 4;
    *(u32 *)(obj + 0x1090) = 4;
    return (void *)(uintptr_t)((s32)(uintptr_t)obj);
}
