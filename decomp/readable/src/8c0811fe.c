#include "game.h"

/* The word just after g_padPortIds: the primary pad slot, or 0 when none is claimed. */
static u32 *PrimaryPadWord(void)
{
    return (u32 *)((u8 *)g_padPortIds + 0x10);
}

/* Reads one Maple pad into its slot: the analog sticks and triggers from the port's device record, the held
 * buttons plus the stick directions as bits, and the claim on the primary pad (g_exitRequest bit 0). */
void Lib_PadReadSlot(PadSlot *pad)
{
    const u32 *portId;
    u32 deviceAddr;
    const u8 *device;
    f32 stickX;
    f32 stickY;
    f32 limitLow;
    f32 limitHigh;
    u32 bits;
    u32 buttonMask;
    u32 *primaryWord;

    portId = (const u32 *)(uintptr_t)pad->port;
    deviceAddr = fn_8c0b3784((s32)*portId);
    if (deviceAddr == 0) {
        return;
    }
    device = (const u8 *)(uintptr_t)deviceAddr;

    pad->stick_x = Math_LerpProgress(-1.0f, 1.0f, 255.0f, (f32)*(const s16 *)(device + 0x1c) + 128.0f);
    pad->stick_y = Math_LerpProgress(1.0f, -1.0f, 255.0f, (f32)*(const s16 *)(device + 0x1e) + 128.0f);
    pad->trigger = Math_LerpProgress(0.0f, 1.0f, 255.0f, (f32)*(const u16 *)(device + 0x1a));
    pad->trigger_b = Math_LerpProgress(0.0f, 1.0f, 255.0f, (f32)*(const u16 *)(device + 0x18));

    /* A stick past two thirds of its range sets a direction bit. */
    limitLow = -0.6666667f;
    limitHigh = 0.6666666f;
    stickX = pad->stick_x;
    stickY = pad->stick_y;
    bits = 0;
    if (limitLow > stickX) {
        bits |= 0x40000000u;
    }
    bits |= *(const u32 *)(device + 0x08);
    if (stickX > limitHigh) {
        bits |= 0x80000000u;
    }
    if (limitLow > stickY) {
        bits |= 0x20000000u;
    }
    if (stickY > limitHigh) {
        bits |= 0x10000000u;
    }
    pad->held = bits;

    if ((g_exitRequest & 1u) != 0) {
        return;
    }

    /* B, A, Start, Y and X held together claims the primary pad; releasing them frees it again. */
    buttonMask = PAD_B | PAD_A | PAD_START | PAD_Y | PAD_X;
    primaryWord = PrimaryPadWord();
    if ((pad->held & buttonMask) == buttonMask) {
        if (*primaryWord == 0) {
            g_exitRequest |= 1u;
            *primaryWord = (u32)(uintptr_t)pad;
        }
    } else if (*primaryWord == (u32)(uintptr_t)pad) {
        *primaryWord = 0;
        g_exitRequest &= 0xfffffffeu;
    }
}
