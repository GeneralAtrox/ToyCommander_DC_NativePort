#include "game.h"

/* Adds the directory at path to the directory cache, then each subdirectory below it, depth first. */
void DirCache_AddTree(char *path)
{
    DirCacheNode *node;
    FsDirRec *dirrec;
    FsDirEntry *entry;
    char child_path[0x140];
    s32 last_index;
    char last_char;
    u32 saved_r4;
    s32 count;
    s32 i;

    node = DirCache_AddDir(path);
    if (node == NULL) {
        return;
    }
    dirrec = node->dirrec;

    /* Make sure the path ends with a separator before a name is appended. */
    last_index = (s32)strlen(path) - 1;
    last_char = path[last_index];
    if (last_char != '\\' && last_char != ':' && last_char != '/') {
        path[last_index + 1] = '\\';
        path[last_index + 2] = '\0';
    }

    /* Shc_StrCpyUnaligned's third argument is whatever the original left in r4: the path's last index, then
     * the child buffer once a subdirectory has been visited. */
    saved_r4 = (u32)last_index;
    count = dirrec->count;
    for (i = 0; i < count; i++) {
        entry = &dirrec->entries[i];
        if ((entry->flags & FS_DIRENT_DIRECTORY) == 0) {
            continue;
        }
        Shc_StrCpyUnaligned(child_path, path, saved_r4);
        saved_r4 = (u32)(uintptr_t)child_path;
        strcat(child_path, entry->name);
        DirCache_AddTree(child_path);
    }
}
