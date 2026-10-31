#include "game.h"

/* The 32-bit word at offset off of the decoder state. */
static u32 *state_word(u8 *state, u32 off)
{
    return (u32 *)(state + off);
}

/* Reads the next stream byte, decrypted with the rolling 4-byte key at 0x10f8. */
static u32 next_byte(u8 *state)
{
    u32 *src = state_word(state, 0x1044u);
    u32 *key_pos = state_word(state, 0x10fcu);
    const u8 *in = (const u8 *)(uintptr_t)*src;
    u32 key_index = *key_pos;

    *src += 1u;
    *key_pos += 1u;
    return (u32)in[0] ^ (u32)state[0x10f8u + (key_index & 3u)];
}

/* Reads a 0xa0000109 block header (three encrypted bytes), sizes the work buffer for it (grows it when too small)
 * and lays out the sub-buffers inside it. Returns 0 (also when there is no block), -1 on a read error, -2 when
 * the buffer cannot be allocated. */
u32 Lib_MovieReadBlockHeader(void *state)
{
    s32 param_1 = (s32)(uintptr_t)state;
    u8 *state_local = (u8 *)(uintptr_t)(u32)param_1;
    s32 status;
    u32 width;
    u32 height;
    u32 count;
    u32 size;
    u32 offset;
    u32 buffer;

    status = (s32)Stream_ExpectTag(param_1, (s32)0xa0000109u);
    if (status < 0) {
        return 0xffffffffu;
    }
    if (status == 0) {
        return 0u;
    }

    *state_word(state_local, 0x2a0u) = next_byte(state_local);
    width = *state_word(state_local, 0x2a0u);

    *(u16 *)(state_local + 0x54u) = (u16)next_byte(state_local);
    count = (u32)*(u16 *)(state_local + 0x54u) + 1u;
    *state_word(state_local, 0x108cu) = count;

    *(u16 *)(state_local + 0x56u) = (u16)next_byte(state_local);
    height = (u32)(s32)*(s16 *)(state_local + 0x56u);

    size = (height * 8u + ((u32)state_local[0x59u] + 1u) * 4u) * width + count * 10u;

    if ((s32)size > (s32)*state_word(state_local, 0x10a4u)) {
        void *old = (void *)(uintptr_t)*state_word(state_local, 0x10a0u);
        void *mem;

        if (old != NULL) {
            Mem_Free(old);
        }
        mem = Mem_Calloc(((s32)size + 7) / 8, 8, 0u);
        *state_word(state_local, 0x10a0u) = (u32)(uintptr_t)mem;
        if (mem == NULL) {
            *state_word(state_local, 0x10a4u) = 0u;
            return 0xfffffffeu;
        }
        *state_word(state_local, 0x10a4u) = size;
    }

    /* The sub-buffers are laid out from the end of the block downwards. */
    buffer = *state_word(state_local, 0x10a0u);
    *state_word(state_local, 0x1080u) = buffer;
    offset = size - count * 2u;
    *state_word(state_local, 0x2bcu) = buffer + offset;
    *state_word(state_local, 0x2c0u) = buffer + offset;
    offset -= count * 8u;
    *state_word(state_local, 0x105cu) = buffer + offset;
    offset -= height * width * 8u;
    *state_word(state_local, 0x1088u) = buffer + offset;
    return 0u;
}
