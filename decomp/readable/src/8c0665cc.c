#include "game.h"

/* Appends a button name to text, after " / " unless text is still empty. */
static void append_button_name(char *text, const char *name)
{
    if (text[0] != 0) {
        strcat(text, g_strSlashSep);
    }
    strcat(text, name);
}

/* Appends the joypad buttons in buttons, in the order of g_joyButtonNames. */
static void append_joy_buttons(char *text, u32 buttons)
{
    if (buttons & PAD_A) {
        append_button_name(text, g_joyButtonNames[0]);
    }
    if (buttons & PAD_B) {
        append_button_name(text, g_joyButtonNames[1]);
    }
    if (buttons & 0x1u) {
        append_button_name(text, g_joyButtonNames[2]);
    }
    if (buttons & PAD_X) {
        append_button_name(text, g_joyButtonNames[3]);
    }
    if (buttons & PAD_Y) {
        append_button_name(text, g_joyButtonNames[4]);
    }
    if (buttons & 0x100u) {
        append_button_name(text, g_joyButtonNames[5]);
    }
    if (buttons & 0x20000u) {
        append_button_name(text, g_joyButtonNames[6]);
    }
    if (buttons & 0x10000u) {
        append_button_name(text, g_joyButtonNames[7]);
    }
    if (buttons & PAD_START) {
        append_button_name(text, g_joyButtonNames[8]);
    }
    if (buttons & 0x10000000u) {
        append_button_name(text, g_joyButtonNames[9]);
    }
    if (buttons & 0x20000000u) {
        append_button_name(text, g_joyButtonNames[10]);
    }
    if (buttons & 0x40000000u) {
        append_button_name(text, g_joyButtonNames[11]);
    }
    if (buttons & 0x80000000u) {
        append_button_name(text, g_joyButtonNames[12]);
    }
    if (buttons & 0x1000u) {
        append_button_name(text, g_joyButtonNames[13]);
    }
    if (buttons & 0x2000u) {
        append_button_name(text, g_joyButtonNames[14]);
    }
    if (buttons & 0x4000u) {
        append_button_name(text, g_joyButtonNames[15]);
    }
    if (buttons & 0x8000u) {
        append_button_name(text, g_joyButtonNames[16]);
    }
    if (buttons & PAD_UP) {
        append_button_name(text, g_joyButtonNames[17]);
    }
    if (buttons & PAD_DOWN) {
        append_button_name(text, g_joyButtonNames[18]);
    }
    if (buttons & PAD_LEFT) {
        append_button_name(text, g_joyButtonNames[19]);
    }
    if (buttons & PAD_RIGHT) {
        append_button_name(text, g_joyButtonNames[20]);
    }
}

/* Appends the mouse buttons in buttons (bits 0..2), in the order of g_mouseButtonNames. */
static void append_mouse_buttons(char *text, u32 buttons)
{
    if (buttons & MOUSE_LEFT) {
        append_button_name(text, g_mouseButtonNames[0]);
    }
    if (buttons & MOUSE_RIGHT) {
        append_button_name(text, g_mouseButtonNames[1]);
    }
    if (buttons & MOUSE_MIDDLE) {
        append_button_name(text, g_mouseButtonNames[2]);
    }
}

/* Writes the binding's button names into g_inputBindingText, e.g. "A / B (Joy 1)"; other devices give "". */
char *Input_FormatBinding(const InputBinding *b)
{
    char *text = g_inputBindingText;

    text[0] = 0;
    if (b->device == INPUT_DEVICE_JOYPAD) {
        append_joy_buttons(text, b->buttons);
        strcat(text, g_strJoyOpen);
        strcat(text, Text_FormatInt(b->joy));
        strcat(text, g_strCloseParen);
    } else if (b->device == INPUT_DEVICE_MOUSE) {
        append_mouse_buttons(text, b->buttons);
    }
    return text;
}
