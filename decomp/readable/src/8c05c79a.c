#include "game.h"

/* Records the load error in g_fileError and formats the message for path into g_fileErrorText. */
static void Model_ReportLoadError(s32 code, const char *fmt, const char *path)
{
    g_fileError = code;
    sprintf(g_fileErrorText, fmt, (u32)(uintptr_t)path);
}

/* Loads a model file: a BODY chunk becomes a new mesh, MATS and TEXS give its material and texture lists.
 * With resolve set, the mesh's references are resolved. Returns the mesh, or 0 when the file cannot be read. */
Mesh *Model_LoadFile(const char *path, u32 *out_size, s32 resolve)
{
    u8 *base;
    u8 *end;
    u8 *cur;
    u8 *chunk;
    u32 tag;
    u32 size;
    u32 loaded_size = 0;
    Mesh *mesh = NULL;
    s32 failed = 0;
    LibMaterialList materials;
    StrList names;

    base = (u8 *)File_LoadMalloc(path);
    if (base == NULL) {
        return NULL;
    }
    materials.entries = NULL;
    materials.count = 0;
    names.data = NULL;
    names.size = 0;

    end = base + g_fileLoadSize;
    cur = base;
    while (cur < end) {
        tag = *(const u32 *)cur;
        size = *(const u32 *)(cur + 4);
        chunk = cur + 8;

        if (tag == 0x59444f42u) { /* "BODY" */
            if (*(const u16 *)chunk != MODEL_VERSION) {
                Model_ReportLoadError(FILE_ERR_NOT_OBJECT, g_strObjNotObjectFile, path);
                failed = 1;
                break;
            }
            mesh = (Mesh *)Mem_AllocAligned(size);
            if (mesh == NULL) {
                Model_ReportLoadError(FILE_ERR_NO_MEMORY, g_strObjNotEnoughMem, path);
                failed = 1;
                break;
            }
            Mem_Copy(mesh, chunk, size);
            loaded_size = size;
            if (out_size != NULL) {
                *out_size = size;
            }
        } else if (tag == 0x5354414du) { /* "MATS": one descriptor per material */
            materials.entries = chunk;
            materials.count = (s32)Shc_DivU32(LIB_MATERIAL_DESC_SIZE, size);
        } else if (tag == 0x53584554u) { /* "TEXS": texture names, separated by control characters */
            names.data = (const char *)chunk;
            names.size = StrList_CountSeparators((const char *)chunk, size);
        }

        cur = chunk + size;
    }

    if (!failed) {
        if (mesh != NULL && resolve != 0) {
            Mesh_ResolveRefs(mesh,
                             (RefResolveFn)Texture_LoadFromList, &names,
                             (RefResolveFn)Lib_MaterialLoadFromList, &materials,
                             (RefErrorFn)Material_AcquireForError);
        }
        g_fileLoadSize = loaded_size;
    }

    Mem_FreeAligned(base);
    return mesh;
}
