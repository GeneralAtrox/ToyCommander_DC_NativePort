#include "game.h"

/* Allocates the position, screen point and normal buffers of the mesh projection, each once. If one allocation
 * fails, the buffers this call allocated are freed again. Returns 1 when all three buffers exist. */
s32 Mesh_AllocVertexBuffers(void)
{
    if (g_meshPositions == NULL) {
        g_meshPositions = Mem_AllocAligned32(24000);
        if (g_meshPositions == NULL) {
            return 0;
        }
    }

    if (g_meshScreenPoints == NULL) {
        g_meshScreenPoints = Mem_AllocAligned32(32000);
        if (g_meshScreenPoints == NULL) {
            Mem_FreeAligned((void *)g_meshPositions);
            g_meshPositions = NULL;
            return 0;
        }
    }

    if (g_meshNormals != NULL) {
        return 1;
    }
    g_meshNormals = Mem_AllocAligned32(24000);
    if (g_meshNormals != NULL) {
        return 1;
    }

    Mem_FreeAligned((void *)g_meshScreenPoints);
    g_meshScreenPoints = NULL;
    Mem_FreeAligned((void *)g_meshPositions);
    g_meshPositions = NULL;
    return 0;
}
