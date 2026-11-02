#include "game.h"

/* The two 32-byte store queues, with the window mapped onto RAM: a store goes to memory and to word
 * (addr >> 2) & 15 of the queues; a pref sends the queue selected by bit 5 of its address to the 32-byte line
 * it names, so the words of that line no store reached get the queue's old contents. queue is NULL when the
 * writer is not in the store-queue window: then a pref does nothing. */
typedef struct ListWriter {
    u32 *queue;
    u32 words[16];
} ListWriter;

typedef union FloatBits {
    f32 f;
    u32 u;
} FloatBits;

static void writer_put(ListWriter *writer, u32 addr, u32 value)
{
    if (writer->queue != NULL) {
        writer->queue[(addr >> 2) & 15u] = value;
    }
    *(u32 *)(uintptr_t)addr = value;
}

static void writer_put_float(ListWriter *writer, u32 addr, f32 value)
{
    FloatBits bits;

    bits.f = value;
    writer_put(writer, addr, bits.u);
}

/* pref: send the queue that holds addr's line to that line. */
static void writer_send(ListWriter *writer, u32 addr)
{
    u32 *line;
    const u32 *src;
    int i;

    if (writer->queue == NULL) {
        return;
    }
    line = (u32 *)(uintptr_t)(addr & ~0x1fu);
    src = writer->queue + ((addr >> 2) & 8u);
    for (i = 0; i < 8; i++) {
        line[i] = src[i];
    }
}

/* The queues hold what the stream sent before: the words below the start in the start's own line, then the
 * line each queue sent last (0x40 bytes back for the start's queue, 0x20 back for the other one). */
static void writer_init(ListWriter *writer, u32 start)
{
    u32 *line;
    u32 own;
    u32 other;
    u32 first_slot;
    u32 i;

    if ((start & 0xfc000000u) != 0xe0000000u) {
        writer->queue = NULL;
        return;
    }
    writer->queue = writer->words;
    line = (u32 *)(uintptr_t)(start & ~0x1fu);
    own = (start >> 2) & 8u;
    other = own ^ 8u;
    first_slot = (start >> 2) & 7u;
    for (i = 0; i < 8; i++) {
        if (i < first_slot) {
            writer->words[own + i] = line[i];
        } else {
            writer->words[own + i] = line[(s32)i - 16];
        }
        writer->words[other + i] = line[(s32)i - 8];
    }
}

/* Writes the PVR user-clip list record (a global parameter word, a clip triangle strip that hides nothing,
 * then the tile rectangle x0, y0, x1, y1) at the list pointer in r14 and advances it by 0xc0. */
void Pvr_EmitListClip(u32 pcw, s32 x0, s32 y0, s32 x1, s32 y1)
{
    ListWriter writer;
    u32 out;

    out = sh4_r(14);
    writer_init(&writer, out);

    writer_put(&writer, out + 0x0c, 0);
    writer_put(&writer, out + 0x08, 0);
    writer_put(&writer, out + 0x04, 0);
    writer_put(&writer, out + 0x00, pcw);
    writer_send(&writer, out);

    writer_put_float(&writer, out + 0x4c, -0.5f);
    writer_put_float(&writer, out + 0x48, -1.5f);
    writer_put_float(&writer, out + 0x44, 0.099999994f);
    writer_put_float(&writer, out + 0x40, -0.5f);
    writer_put_float(&writer, out + 0x3c, -0.5f);
    writer_put_float(&writer, out + 0x38, 0.099999994f);
    writer_put_float(&writer, out + 0x34, -1.0f);
    writer_put_float(&writer, out + 0x30, -0.5f);
    writer_put_float(&writer, out + 0x2c, 0.099999994f);
    writer_put_float(&writer, out + 0x28, -1.0f);
    writer_put_float(&writer, out + 0x24, -1.5f);
    writer_put(&writer, out + 0x20, 0xf0000000u);
    writer_send(&writer, out + 0x20);
    writer_send(&writer, out + 0x40);
    writer_send(&writer, out + 0x60);
    writer_send(&writer, out + 0x80);

    writer_put(&writer, out + 0xa0, 0x20000000u);
    sh4_set_r(14, out + 0xc0u);
    writer_put(&writer, out + 0xbc, (u32)y1);
    writer_put(&writer, out + 0xb8, (u32)x1);
    writer_put(&writer, out + 0xb4, (u32)y0);
    writer_put(&writer, out + 0xb0, (u32)x0);
    writer_send(&writer, out + 0xb0);
}
