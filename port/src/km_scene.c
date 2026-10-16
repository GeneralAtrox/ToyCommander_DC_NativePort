/* Toy Commander's platform layer: Kamui 2's scene and pass calls, bound to TC's own display code. The game writes its vertex lists straight into the vertex buffer
 * Pvr_SetDisplayMode allocated (g_kmConfig.vertex_buffer, banks of g_kmConfig.vertex_buffer_size / bank count):
 * each list's write address is its start XOR PVR_ADDR_XOR (Pvr_BeginPass). On the console that address is a store
 * queue one; here the starts are chosen so the XOR gives the list's cached RAM address and the game's writes land
 * in guest RAM. The lists sit one after another in the bank, in PVR_PASS_LIST_* order, g_listSizes bytes each.
 * Each scene takes the next bank. The renderer (phase D) reads the lists from here. */
#include "game.h"
#include "platform.h"

#define KM_OK 0
#define RAM_CACHED(addr) (((addr) & 0x1fffffffu) | 0x80000000u)

static u32 g_list_starts[PVR_LIST_COUNT];
static u32 g_bank;

/* The cached RAM address where the current bank begins. */
static u32 bank_base(void)
{
    const KMSYSTEMCONFIGSTRUCT *km = &g_kmConfig;
    u32 banks = km->vertex_bank_count ? km->vertex_bank_count : 1u;
    return RAM_CACHED((u32)(uintptr_t)km->vertex_buffer) + g_bank * (km->vertex_buffer_size / banks);
}

s32 kmBeginScene(KMSYSTEMCONFIGSTRUCT *config)
{
    u32 banks = config->vertex_bank_count ? config->vertex_bank_count : 1u;
    if (!config->vertex_buffer) return -1;
    g_bank = (g_bank + 1u) % banks;
    g_vertexBuffer.pass = &config->passes[0];
    return KM_OK;
}

s32 kmBeginPass(KMVERTEXBUFFDESC *vertexBuffer)
{
    u32 at = bank_base();
    for (int i = 0; i < PVR_LIST_COUNT; i++) {
        g_list_starts[i] = at ^ PVR_ADDR_XOR;
        at += g_listSizes[i];
    }
    vertexBuffer->list_starts = g_list_starts;
    return KM_OK;
}

s32 kmEndPass(KMVERTEXBUFFDESC *vertexBuffer)
{
    vertexBuffer->pass++;
    return KM_OK;
}

s32 kmEndScene(KMSYSTEMCONFIGSTRUCT *config)
{
    (void)config;
    return KM_OK;
}
