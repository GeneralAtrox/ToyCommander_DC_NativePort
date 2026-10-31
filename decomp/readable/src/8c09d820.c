#include "game.h"

/* One 8-byte command of the stream: code bit 0 = "new block", code >> 1 = byte offset of its handler. */
typedef struct StreamCmd {
    s16 code;
    u8 count;
    u8 unused;
    s32 src_offset;          /* with code bit 0: byte offset of the source words from the output */
} StreamCmd;

struct CmdStream;
typedef void (*CmdHandler)(struct CmdStream *stream, u32 count, void *handler, StreamCmd *cmd);

typedef struct CmdStream {
    u8 *base;                /* 0x00: records of 8 bytes the index stream selects */
    StreamCmd *cmd;          /* 0x04: current command */
    u8 *handlers;            /* 0x08: handler table, indexed by byte offset */
    u32 unknown_0c;
    CmdHandler handler;      /* 0x10: handler of the next command */
} CmdStream;

/* Run the commands of the stream that share the handler `handler`: emit their words (source word plus a running
 * sum of deltas, four copies each) to the output in r14, then jump to the next command's handler. The running
 * state lives in r8..r14 (deltas, index streams, sum, source and output) and is passed on to the handler. */
void Lib_UnpackDeltaRun3(void *stream, u32 run_handler)
{
    u32 param_1 = (u32)(uintptr_t)stream;
    s32 param_2 = run_handler;
    CmdStream *stream_local = (CmdStream *)(uintptr_t)param_1;
    const s32 *deltas = (const s32 *)(uintptr_t)sh4_r(8);
    const s8 *record_index = (const s8 *)(uintptr_t)sh4_r(9);
    const s8 *delta_index = (const s8 *)(uintptr_t)sh4_r(10);
    u32 sum = sh4_r(11);
    const u32 *src = (const u32 *)(uintptr_t)sh4_r(13);
    u32 *out = (u32 *)(uintptr_t)sh4_r(14);
    StreamCmd *cmd = stream_local->cmd;
    u32 count = cmd->count;
    u32 handler;
    CmdHandler next;

    if (cmd->code & 1) {
        src = (const u32 *)((u8 *)out + cmd->src_offset);
    }

    /* Gather the following commands as long as they use the same handler. */
    for (;;) {
        cmd++;
        handler = *(u32 *)(stream_local->handlers + (cmd->code >> 1));
        if (cmd->code & 1) {
            break;
        }
        if (handler != (u32)param_2) {
            break;
        }
        count += cmd->count;
    }
    stream_local->cmd = cmd;
    stream_local->handler = (CmdHandler)(uintptr_t)handler;

    count = (u32)((s32)count >> 1);
    do {
        s8 code = *delta_index++;
        u32 value;

        if (code & 1) {
            delta_index = (const s8 *)(stream_local->base + *record_index * 8);
            record_index++;
        }
        value = *src;
        src += 4;
        sum += (u32)deltas[code >> 1];
        value += sum;
        out[0] = value;
        out[1] = value;
        out[2] = value;
        out[3] = value;
        out += 4;
        count--;
    } while (count != 0);

    next = stream_local->handler;
    sh4_set_r(8, (u32)(uintptr_t)deltas);
    sh4_set_r(9, (u32)(uintptr_t)record_index);
    sh4_set_r(10, (u32)(uintptr_t)delta_index);
    sh4_set_r(11, sum);
    sh4_set_r(12, 0u);
    sh4_set_r(13, (u32)(uintptr_t)src);
    sh4_set_r(14, (u32)(uintptr_t)out);
    next(stream_local, count, (void *)next, cmd);
}
