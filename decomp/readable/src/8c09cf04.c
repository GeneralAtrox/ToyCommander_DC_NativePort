#include "game.h"

/* One span command: 8 bytes. op bit 0 = restart the destination, op >> 1 = byte offset of the handler in the
 * handler table. */
typedef struct SpanCmd {
    s16 op;              /* 0x00 */
    u8 count;            /* 0x02: 8-byte units this command covers */
    u8 unknown_03;
    u32 dst_offset;      /* 0x04: with op bit 0: destination = source + this */
} SpanCmd;

struct SpanState;
typedef void (*SpanHandler)(struct SpanState *state, u32 bytes, u32 handler, const SpanCmd *cmd);

typedef struct SpanState {
    u32 unknown_00;
    const SpanCmd *cmd;  /* 0x04: the current command */
    const u8 *handlers;  /* 0x08: handler table (addresses) */
    s32 stride;          /* 0x0c: words per source row */
    u32 handler;         /* 0x10: handler of the current command */
} SpanState;

/* Merges the current span command with the following ones that use the same handler, advances the source (r14)
 * and destination (r13) by the merged length, computes the red/blue (r12) and alpha (r11, in bits 8..15 and
 * 24..31) differences between the last source pixel and the one a row above it, and calls the next command's
 * handler. */
void Gfx_SpanDispatch(void *state, u32 mergeHandler)
{
    s32 state_addr = (s32)(uintptr_t)state;
    s32 mergeHandler_addr = mergeHandler;
    s32 param_1 = state_addr;
    s32 param_2 = mergeHandler_addr;
    SpanState *state_local = (SpanState *)(uintptr_t)param_1;
    u32 dst = sh4_r(13);
    u32 src = sh4_r(14);
    const SpanCmd *cmd = state_local->cmd;
    u32 count = cmd->count;
    u32 handler;
    u32 bytes;
    const u32 *last;
    u32 pixel;
    u32 above;
    u32 ag_delta;
    u32 rb_delta;

    if ((cmd->op & 1) != 0) {
        dst = src + cmd->dst_offset;
    }

    for (;;) {
        cmd++;
        handler = *(const u32 *)(state_local->handlers + (cmd->op >> 1));
        if ((cmd->op & 1) != 0) {
            break;
        }
        if (handler != (u32)param_2) {
            break;
        }
        count += cmd->count;
    }

    state_local->cmd = cmd;
    state_local->handler = handler;

    bytes = count << 3;
    src += bytes;
    dst += bytes;

    last = (const u32 *)(uintptr_t)src - 1;
    pixel = *last;
    above = last[-state_local->stride];

    rb_delta = (pixel & 0x00ff00ffu) - (above & 0x00ff00ffu);
    ag_delta = ((pixel >> 16) & 0xff00u) - ((above >> 16) & 0xff00u);
    ag_delta += ag_delta << 16;

    sh4_set_r(11, ag_delta);
    sh4_set_r(12, rb_delta);
    sh4_set_r(13, dst);
    sh4_set_r(14, src);

    ((SpanHandler)(uintptr_t)state_local->handler)(state_local, bytes, state_local->handler, cmd);
}
