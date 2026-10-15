#include "game.h"

/* Reads one pad through g_padReadFn, then derives the pressed and released bits
 * from the held word before and after the read. */
static void Pad_PollSlot(PadSlot *pad)
{
    u32 heldBefore;
    u32 heldAfter;
    u32 changed;

    heldBefore = pad->held;
    g_padReadFn(pad);
    heldAfter = pad->held;
    changed = heldBefore ^ heldAfter;
    pad->pressed = heldAfter & changed;
    pad->released = heldBefore & changed;
}

/* Polls every present pad once per frame; does nothing without a read function
 * or once the pads have already been polled. */
void Pad_PollAll(void)
{
    PadSlot *pad;
    s32 i;

    if (g_padReadFn == 0) {
        return;
    }
    if (g_padsPolled != 0) {
        return;
    }

    pdExecPeripheralServer();

    for (i = 0; i < PAD_SLOT_COUNT; i++) {
        pad = &g_pads[i];
        if ((pad->type & PAD_SLOT_ABSENT) == 0) {
            Pad_PollSlot(pad);
        }
    }

    g_padsPolled = 1;
}
