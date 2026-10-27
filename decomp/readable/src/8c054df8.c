#include "game.h"

/* A stick moves the cursor only past a dead zone of 0.01, at half its deflection. */
static f32 Mouse_StickMove(f32 stick)
{
    if ((stick > 0.01f) || (stick < -0.01f)) {
        return stick * 0.5f;
    }
    return 0.0f;
}

/* Moves the mouse cursor from the pad each frame: the d-pad and the sticks move it, it is kept on screen and
 * snapped to whole pixels, and the pad buttons set the mouse button bits in g_mouseButtons. */
void Mouse_Update(void)
{
    InputHookFn inputHook;
    PadSlot *pad;
    s32 slot;
    u32 held;
    f32 stick_x;
    f32 stick_y;
    f32 move_x;
    f32 move_y;
    f32 max_x;
    f32 max_y;

    g_mouseButtons = 0u;
    if (g_mouseCursorOn == 0) {
        return;
    }
    g_mousePad = -1;

    inputHook = g_inputHookFn;
    if (inputHook != NULL) {
        inputHook(NULL);
    }
    Pad_PollAll();

    for (slot = PAD_SLOT_COUNT - 1; slot >= 0; slot--) {
        if ((g_pads[slot].type & PAD_SLOT_ABSENT) == 0u) {
            g_mousePad = slot;
            break;
        }
    }
    if (g_mousePad < 0) {
        return;
    }
    pad = &g_pads[g_mousePad];

    held = pad->held;
    if ((held & PAD_LEFT) != 0u) {
        g_mouseX = g_mouseX - 1.0f;
    }
    if ((held & PAD_RIGHT) != 0u) {
        g_mouseX = g_mouseX + 1.0f;
    }
    if ((held & PAD_UP) != 0u) {
        g_mouseY = g_mouseY - 1.0f;
    }
    if ((held & PAD_DOWN) != 0u) {
        g_mouseY = g_mouseY + 1.0f;
    }

    stick_x = Mouse_StickMove(pad->stick_x);
    stick_y = Mouse_StickMove(pad->stick_y);

    /* Horizontal: the stick moves the cursor, and the movement is tracked for this frame. */
    g_mouseX = sh4_fmac(stick_x, g_timeStep, g_mouseX);
    move_x = g_mouseX - g_mouseLastX;
    g_mouseMoveX = g_mouseMoveX + move_x;
    if (g_mouseX < 0.0f) {
        g_mouseX = 0.0f;
    }
    max_x = g_screenWidth - 1.0f;
    if (g_mouseX > max_x) {
        g_mouseX = max_x;
    }
    g_mouseX = floorf(g_mouseX + 0.5f);
    g_mouseLastX = g_mouseX;

    /* Vertical: stick up is screen up, so the cursor moves against the stick. */
    g_mouseY = g_mouseY - g_timeStep * stick_y;
    move_y = g_mouseY - g_mouseLastY;
    g_mouseMoveY = g_mouseMoveY + move_y;
    if (g_mouseY < 0.0f) {
        g_mouseY = 0.0f;
    }
    max_y = g_screenHeight - 1.0f;
    if (g_mouseY > max_y) {
        g_mouseY = max_y;
    }
    g_mouseY = floorf(g_mouseY + 0.5f);
    g_mouseLastY = g_mouseY;

    held = pad->held;
    if ((held & MOUSE_PAD_LEFT) != 0u) {
        g_mouseButtons = MOUSE_LEFT;
    }
    if ((held & MOUSE_PAD_RIGHT) != 0u) {
        g_mouseButtons |= MOUSE_RIGHT;
    }
    if ((held & MOUSE_PAD_MIDDLE) != 0u) {
        g_mouseButtons |= MOUSE_MIDDLE;
    }
}
